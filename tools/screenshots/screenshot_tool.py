#!/usr/bin/env python3
"""
RailControl screenshot tool: list generator and image generator for the popups and buttons of the web UI.

    list    Crawls the web UI and creates or updates the image list (CSV).
            Existing rows are kept unchanged (so image names, types and URLs can be edited by hand),
            empty URLs are filled in and newly found popups/tabs/buttons are added.
            The list is always written sorted by the image name.
            The column "documentation" is recomputed (see check).

    check   Only recomputes the column "documentation" (and empty types) by comparing the image list
            with the Documentation directory. Needs neither RailControl nor Firefox.

    images  Creates the images listed in the image list, popups optionally in all languages,
            buttons once (language independent). Rows marked as "excluded" are skipped,
            unless --include-excluded is given.

    list and images always start an own RailControl with a database in a temporary directory
    on a free port and stop it afterwards. So the images do not depend on the local layout and are reproducible.
    An already running RailControl is not used and not affected.
    If the database export tools/screenshots/screenshots.sql (see --database) exists, it is imported at the start
    (RailControl argument --import) and the sample objects are looked up by name.
    Otherwise RailControl starts with an empty database, the sample objects are created and the database is
    exported to that file, so the next run is faster. Delete the file to recreate it (e.g. after adding SAMPLE_CONTROLS).
    Popup URLs with fixed ids (e.g. ...&loco=3) fail, use placeholders instead (see below).
    The sample objects are one control of every hardware type (see SAMPLE_CONTROLS) and
    one object of every other type per language (en, de, es) with a name in that language (see SAMPLE_OBJECTS).
    Popup URLs can reference them by placeholder, e.g. /?cmd=controledit&control={cs2tcp},
    /?cmd=locoedit&loco={loco} (object of the language of the image) or /?cmd=locoedit&loco={loco_de}.
    list writes placeholders instead of the ids of these objects into new rows.
    list and check add a row for the edit popup of every sample control, if missing.

Requirements:
    - Compiled RailControl (list, images), see --railcontrol
    - Firefox (list, images)
    - Python 3.8+ and Selenium 4.11+ (pip install -r tools/screenshots/requirements.txt)
      Selenium Manager downloads geckodriver automatically if it is not in PATH.
    - Works on Linux, Windows and within Cygwin (with the Windows Firefox).

Image list (semicolon separated, UTF-8):

    image;type;documentation;command;tab;url;notes

    image          base name of the image (see --name and --button-name)
    type           popup     popup of the web UI, one image per language
                   button    button of the main menu, one image for all languages
                   other     other image of the web UI (e.g. context menu), created by hand
                   external  image not coming from RailControl (e.g. screenshot of a control), created by hand
    documentation  generated, except "excluded":
                   excluded  set by hand: image is not needed in the documentation. Kept unchanged.
                             "unneeded" is accepted as well. New rows containing "askdelete" get it by default.
                   yes       image exists in the documentation
                   no        image exists in the documentation, but does not come from RailControl (type external)
                   mismatch  image does not exist in the documentation, but with another name. Detected by the hint
                             "documentation: <name>.png" in the notes or guessed by comparing the names
                   missing   image does not exist in the documentation
    command        popup command (cmd=...) or button command (button id skip_<command>)
    tab            tab name inside the popup (empty if the popup has no tabs)
    url            popup URL. Empty: filled in by "list". "manual": has to be set by hand, skipped until then.
                   Popup rows without a URL starting with "/?cmd=" are skipped by "images". Unused for buttons.
    notes          free text. For a mismatch, "[suggestion: ...]" explains how to resolve it (generated, recreated every run)

Examples:
    python3 tools/screenshots/screenshot_tool.py list
    python3 tools/screenshots/screenshot_tool.py check
    python3 tools/screenshots/screenshot_tool.py images
    python3 tools/screenshots/screenshot_tool.py images --languages all --out-dir Documentation
    python3 tools/screenshots/screenshot_tool.py images --filter '^tracks_'
    python3 tools/screenshots/screenshot_tool.py images --type button --out-dir Documentation
"""

import argparse
import csv
import os
import re
import shutil
import socket
import subprocess
import sys
import tempfile
import time
import urllib.parse
import urllib.request


SCRIPT_DIR = os.path.dirname(os.path.abspath(__file__))
REPO_ROOT = os.path.dirname(os.path.dirname(SCRIPT_DIR))
CRAWLER_NAME = 'screenshot_tool.html'
DEFAULT_LIST = os.path.join(SCRIPT_DIR, 'images.csv')
DEFAULT_DATABASE = os.path.join(SCRIPT_DIR, 'screenshots.sql')
EXPORT_HEADER = '-- RailControl database export'  # first line of a database export (see Storage/Sqlite.cpp)
FIELDS = ['image', 'type', 'documentation', 'command', 'tab', 'url', 'notes']

TYPE_POPUP = 'popup'
TYPE_BUTTON = 'button'
TYPE_OTHER = 'other'
TYPE_EXTERNAL = 'external'
TYPES = [TYPE_POPUP, TYPE_BUTTON, TYPE_OTHER, TYPE_EXTERNAL]

DOC_YES = 'yes'
DOC_NO = 'no'
DOC_MISMATCH = 'mismatch'
DOC_MISSING = 'missing'
DOC_EXCLUDED = 'excluded'  # set by hand: image is not needed in the documentation, never recomputed
DOC_EXCLUDED_ALIASES = {DOC_EXCLUDED, 'unneeded', 'notneeded', 'not needed'}
EXCLUDED_BY_DEFAULT = re.compile(r'askdelete')  # newly added rows matching (image or command) are excluded


# ---------------------------------------------------------------------------
# Command line
# ---------------------------------------------------------------------------

def parse_arguments():
    documentation = argparse.ArgumentParser(add_help=False)
    documentation.add_argument('--list', default=DEFAULT_LIST, help='Image list (CSV). Default: tools/screenshots/images.csv')
    documentation.add_argument('--doc-dir', default=os.path.join(REPO_ROOT, 'Documentation'),
                               help='Documentation directory used for the column "documentation". Default: <repository>/Documentation')

    common = argparse.ArgumentParser(add_help=False, parents=[documentation])
    common.add_argument('--firefox', default=None, help='Path to the Firefox binary (optional)')
    common.add_argument('--no-headless', action='store_true', help='Show the Firefox window')
    common.add_argument('--railcontrol', default=None,
                        help='RailControl binary. Default: <repository>/railcontrol')
    common.add_argument('--database', default=DEFAULT_DATABASE,
                        help='Database export with the sample objects. Imported if it exists, otherwise created from an empty '
                             'database. Default: tools/screenshots/screenshots.sql')

    parser = argparse.ArgumentParser(description='List generator and image generator for the RailControl web UI popups and buttons.')
    subparsers = parser.add_subparsers(dest='action', required=True)

    list_parser = subparsers.add_parser('list', parents=[common], help='Create or update the image list')
    list_parser.add_argument('--depth', type=int, default=3, help='Maximum nesting depth of popups. Default: 3')

    subparsers.add_parser('check', parents=[documentation], help='Recompute the column "documentation" of the image list')

    images_parser = subparsers.add_parser('images', parents=[common], help='Create the images of the image list')
    images_parser.add_argument('--languages', default='current',
                               help='current | all | comma separated language keys or codes (e.g. 0,de). Default: current')
    images_parser.add_argument('--type', default='all', choices=['all', TYPE_POPUP, TYPE_BUTTON],
                               help='Type of the images to create. Default: all')
    images_parser.add_argument('--filter', default='', help='Regular expression matched against the image name')
    images_parser.add_argument('--include-excluded', action='store_true',
                               help='Create the images of rows marked as "excluded" in the column "documentation" as well')
    images_parser.add_argument('--out-dir', default=os.path.join(REPO_ROOT, 'screenshots'),
                               help='Output directory. Default: <repository>/screenshots. Use Documentation to update the documentation.')
    images_parser.add_argument('--name', default='{lang}/{image}_{lang}.png',
                               help='File name pattern of popups relative to --out-dir. Placeholders: {lang} {image} {command} {tab}. '
                                    'Default: {lang}/{image}_{lang}.png (same as in Documentation)')
    images_parser.add_argument('--button-name', default='{image}.png',
                               help='File name pattern of buttons relative to --out-dir. Placeholders: {image} {command}. '
                                    'Default: {image}.png (same as in Documentation)')
    images_parser.add_argument('--settle', type=int, default=700, help='Milliseconds to wait after a popup has been loaded. Default: 700')
    return parser.parse_args()


# ---------------------------------------------------------------------------
# Image list
# ---------------------------------------------------------------------------

def is_popup_url(url):
    return url.startswith('/?cmd=')


def guess_type(row):
    if is_popup_url(row['url']) or (row['url'] == 'manual'):
        return TYPE_POPUP
    if row['notes'].lower().startswith('not railcontrol'):
        return TYPE_EXTERNAL
    return TYPE_OTHER


def read_list(file_name):
    if not os.path.exists(file_name):
        return []
    with open(file_name, newline='', encoding='utf-8') as file:
        rows = []
        for row in csv.DictReader(file, delimiter=';'):
            row = {field: (row.get(field) or '').strip() for field in FIELDS}
            if not row['image']:
                continue
            if row['type'] not in TYPES:
                if row['type']:
                    print('Unknown type "{0}" of {1}, guessing the type'.format(row['type'], row['image']))
                row['type'] = guess_type(row)
            if row['documentation'].lower() in DOC_EXCLUDED_ALIASES:
                row['documentation'] = DOC_EXCLUDED
            rows.append(row)
    report_duplicates(rows)
    return rows


def report_duplicates(rows):
    """Two rows with the same image name write the same file, so the later image overwrites the earlier one."""
    names = {}
    for row in rows:
        names.setdefault(row['image'], []).append(row)
    for image, same in names.items():
        if len(same) > 1:
            print('Duplicate image name {0} in {1} rows ({2}): the images overwrite each other, rename them by hand'.format(
                image, len(same), ', '.join('command={0} tab={1}'.format(row['command'], row['tab']) for row in same)))


def unique_image_name(image, rows):
    """Returns image, or image_2, image_3, ... if the name is already used by another row."""
    names = {row['image'] for row in rows}
    if image not in names:
        return image
    number = 2
    while '{0}_{1}'.format(image, number) in names:
        number += 1
    return '{0}_{1}'.format(image, number)


def sort_key(row):
    """Sorts by image name (case insensitive), then by type, command and tab to get a stable order."""
    return (row['image'].lower(), row['image'], row['type'], row['command'], row['tab'])


def write_list(file_name, rows):
    """Writes the image list, always sorted by the image name."""
    with open(file_name, 'w', newline='', encoding='utf-8') as file:
        writer = csv.DictWriter(file, fieldnames=FIELDS, delimiter=';', lineterminator='\n')
        writer.writeheader()
        writer.writerows(sorted(rows, key=sort_key))


def default_image_name(command, tab):
    return command + '_' + tab if tab else command


def default_button_name(command):
    return 'menu_' + command


def row_key(row):
    return (row['type'], row['command'], row['tab'])


# ---------------------------------------------------------------------------
# Documentation
# ---------------------------------------------------------------------------

class Documentation:
    """Images of the documentation: <doc-dir>/<lang>/<stem>_<lang>.png (per language) and <doc-dir>/<stem>.png (buttons)."""

    def __init__(self, doc_dir):
        self.language_stems = set()
        self.root_stems = set()
        if not os.path.isdir(doc_dir):
            print('Documentation directory {0} not found, all images are missing'.format(doc_dir))
            return
        for entry in sorted(os.listdir(doc_dir)):
            path = os.path.join(doc_dir, entry)
            if os.path.isfile(path) and entry.lower().endswith('.png'):
                self.root_stems.add(entry[:-4])
                continue
            if not os.path.isdir(path):
                continue
            suffix = '_' + entry + '.png'
            for name in os.listdir(path):
                if name.endswith(suffix):
                    self.language_stems.add(name[:-len(suffix)])


TOKEN_SUFFIXES = ('askdelete', 'list', 'edit')
IGNORED_TOKENS = {'menu', 'config'}
MIN_PREFIX = 4
DOC_HINT = re.compile(r'documentation:\s*([^\s;]+?)(?:_[a-z]{2})?\.png')
# Generated suggestion in the notes, removed and recreated by every "list" and "check"
SUGGESTION = re.compile(r'\s*\[suggestion:[^\]]*\]')


def strip_suggestion(notes):
    return SUGGESTION.sub('', notes).strip()


def add_suggestion(row, stem):
    if row['type'] == TYPE_BUTTON:
        file_name = stem + '.png'
    else:
        file_name = '<lang>/' + stem + '_<lang>.png'
    text = ("[suggestion: the documentation uses {0}. Rename image '{1}' to '{2}' in this list "
            "or rename the documentation file and its references to '{1}']").format(file_name, row['image'], stem)
    row['notes'] = (row['notes'] + ' ' + text).strip()


def tokens_of(*texts):
    tokens = set()
    for text in texts:
        for token in re.split(r'[^a-z0-9]+', text.lower()):
            if (not token) or (token in IGNORED_TOKENS):
                continue
            tokens.add(token)
            for suffix in TOKEN_SUFFIXES:
                if token.endswith(suffix) and (len(token) > len(suffix)):
                    tokens.add(token[:-len(suffix)])
    return tokens


def tokens_match(a, b):
    shorter, longer = (a, b) if len(a) <= len(b) else (b, a)
    if shorter == longer:
        return True
    return (len(shorter) >= MIN_PREFIX) and longer.startswith(shorter)


def similarity(row, stem):
    """0 if the documentation image stem does not fit the row, otherwise the higher the better."""
    row_tokens = tokens_of(row['image'], row['command'], row['tab'])
    stem_tokens = tokens_of(stem)
    if not stem_tokens:
        return 0
    score = 0.0
    for stem_token in stem_tokens:
        ratios = [min(len(stem_token), len(row_token)) / max(len(stem_token), len(row_token))
                  for row_token in row_tokens if tokens_match(stem_token, row_token)]
        if not ratios:
            return 0
        score += 1 + max(ratios)
    return score


def find_mismatches(rows, candidates):
    """Assigns each documentation image not referenced by the list to at most one row (best fitting first)."""
    pairs = []
    for index, row in enumerate(rows):
        for stem in candidates:
            score = similarity(row, stem)
            if score > 0:
                pairs.append((-score, index, stem))
    pairs.sort()
    result = {}
    used = set()
    for _, index, stem in pairs:
        if (index in result) or (stem in used):
            continue
        result[index] = stem
        used.add(stem)
    return result


def update_documentation(rows, doc_dir):
    """Recomputes the column "documentation". Returns the mismatch suggestions and the images only in the documentation."""
    documentation = Documentation(doc_dir)
    suggestions = []
    unreferenced = []
    for row in rows:
        row['notes'] = strip_suggestion(row['notes'])
    # Buttons are language independent (<doc-dir>/<image>.png), all other types are per language
    groups = [
        (documentation.root_stems, [row for row in rows if row['type'] == TYPE_BUTTON]),
        (documentation.language_stems, [row for row in rows if row['type'] != TYPE_BUTTON]),
    ]
    for stems, typed_rows in groups:
        candidates = stems - {row['image'] for row in typed_rows}
        # Rows excluded by hand keep their value and take no part in the mismatch detection
        typed_rows = [row for row in typed_rows if row['documentation'] != DOC_EXCLUDED]
        not_found = [row for row in typed_rows if row['image'] not in stems]
        # Explicit hint in the notes ("documentation: <name>.png") has priority over the heuristic
        mismatches = {}
        for index, row in enumerate(not_found):
            hint = DOC_HINT.search(row['notes'])
            if hint and (hint.group(1) in stems):
                mismatches[index] = hint.group(1)
        remaining = [index for index in range(len(not_found)) if index not in mismatches]
        guessed = find_mismatches([not_found[index] for index in remaining], candidates - set(mismatches.values()))
        for position, stem in guessed.items():
            mismatches[remaining[position]] = stem
        for row in typed_rows:
            if row['image'] in stems:
                row['documentation'] = DOC_NO if row['type'] == TYPE_EXTERNAL else DOC_YES
                continue
            row['documentation'] = DOC_MISSING
        for index, stem in sorted(mismatches.items()):
            not_found[index]['documentation'] = DOC_MISMATCH
            add_suggestion(not_found[index], stem)
            suggestions.append((not_found[index], stem))
        unreferenced += sorted(candidates - set(mismatches.values()))
    return suggestions, unreferenced


def report_documentation(rows, suggestions, unreferenced):
    counts = {}
    for row in rows:
        counts[row['documentation']] = counts.get(row['documentation'], 0) + 1
    print('Documentation: ' + ', '.join('{0} {1}'.format(counts.get(state, 0), state)
                                        for state in [DOC_YES, DOC_NO, DOC_MISMATCH, DOC_MISSING, DOC_EXCLUDED]))
    for row, match in suggestions:
        print('Mismatch: {0} ({1}) is probably {2} in the documentation'.format(row['image'], row['type'], match))
    for stem in unreferenced:
        print('Only in the documentation (not in the image list): ' + stem)


# ---------------------------------------------------------------------------
# Browser
# ---------------------------------------------------------------------------

def import_selenium():
    global webdriver, By, SeleniumManager, Options, Service
    try:
        from selenium import webdriver
        from selenium.webdriver.common.by import By
        from selenium.webdriver.common.selenium_manager import SeleniumManager
        from selenium.webdriver.firefox.options import Options
        from selenium.webdriver.firefox.service import Service
    except ImportError:
        sys.exit('Selenium is missing. Install it with: pip install -r tools/screenshots/requirements.txt')


def is_reachable(base_url):
    try:
        with urllib.request.urlopen(base_url + '/style.css', timeout=5) as response:
            response.read()
        return True
    except Exception:
        return False


# ---------------------------------------------------------------------------
# Own RailControl instance with an empty database
# ---------------------------------------------------------------------------

START_ATTEMPTS = 3      # number of ports tried, if RailControl can not be reached
POLL_ATTEMPTS = 20      # number of checks per start attempt
POLL_INTERVAL = 0.5     # seconds between two checks
SHUTDOWN_TIMEOUT = 10   # seconds to wait for a graceful shutdown


def free_port():
    """Asks the operating system for a free TCP port. It is released before RailControl is started,
    so another process may take it in between. This is handled by retrying with a new port."""
    with socket.socket(socket.AF_INET, socket.SOCK_STREAM) as sock:
        sock.bind(('127.0.0.1', 0))
        return sock.getsockname()[1]


def find_railcontrol(binary):
    candidates = [binary] if binary else [os.path.join(REPO_ROOT, 'railcontrol'), os.path.join(REPO_ROOT, 'railcontrol.exe')]
    for candidate in candidates:
        if os.path.isfile(candidate):
            return os.path.abspath(candidate)
    sys.exit('RailControl binary not found ({0}). Compile RailControl first or use --railcontrol.'.format(', '.join(candidates)))


class RailControlInstance:
    """RailControl started by this tool in a temporary directory, with an empty database or with the content
    of import_file (database export). The working directory is the repository, because RailControl serves the files of ./html."""

    def __init__(self, binary, import_file=None):
        self.binary = find_railcontrol(binary)
        self.import_file = os.path.abspath(import_file) if import_file else None
        self.directory = None
        self.process = None
        self.base_url = None

    def start(self):
        self.directory = tempfile.mkdtemp(prefix='railcontrol_screenshots_')
        for _ in range(START_ATTEMPTS):
            if self.try_start(free_port()):
                if self.import_file:
                    print('RailControl started with {0} at {1}'.format(self.import_file, self.base_url))
                else:
                    print('RailControl started with an empty database at {0}'.format(self.base_url))
                return self.base_url
        log = self.read_log()
        self.remove_directory()
        if self.import_file:
            log += '\nIf {0} can not be imported, delete it to recreate it.'.format(self.import_file)
        sys.exit('Could not start RailControl {0}.\n{1}'.format(self.binary, log))

    def try_start(self, port):
        # every attempt starts with an empty database, a failed attempt may have created one
        database = os.path.join(self.directory, 'railcontrol.sqlite')
        if os.path.exists(database):
            os.remove(database)
        # Config.cpp reads the values literally: no quotes, otherwise they are part of the value
        config_file = os.path.join(self.directory, 'railcontrol.conf')
        with open(config_file, 'w', encoding='utf-8') as file:
            file.write('dbfilename = {0}\n'
                       'webserverport = {1}\n'
                       'dbkeepbackups = 0\n'
                       'logkeepbackups = 0\n'.format(database, port))
        command = [self.binary, '--silent', '--config=' + config_file, '--logfile=' + self.log_file()]
        if self.import_file:
            # the import is done before the data is loaded, so RailControl starts with the imported objects
            command.append('--import=' + self.import_file)
        self.process = subprocess.Popen(command, cwd=REPO_ROOT,
                                        stdin=subprocess.DEVNULL, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
        self.base_url = 'http://127.0.0.1:{0}'.format(port)
        for _ in range(POLL_ATTEMPTS):
            if self.process.poll() is not None:
                return False
            if is_reachable(self.base_url):
                return True
            time.sleep(POLL_INTERVAL)
        # Not reachable (e.g. port taken by another process in the meantime). Do not use the command
        # 'shutdown' here, because the port may belong to another RailControl.
        self.terminate()
        return False

    def stop(self):
        if (self.process is not None) and (self.process.poll() is None):
            try:
                urllib.request.urlopen(self.base_url + '/?cmd=shutdown', timeout=SHUTDOWN_TIMEOUT).read()
            except Exception:
                # RailControl may close the connection while shutting down
                pass
            try:
                self.process.wait(timeout=SHUTDOWN_TIMEOUT)
            except subprocess.TimeoutExpired:
                print('RailControl did not shut down via web server, terminating it')
                self.terminate()
        self.remove_directory()

    def terminate(self):
        if (self.process is None) or (self.process.poll() is not None):
            return
        self.process.terminate()
        try:
            self.process.wait(timeout=SHUTDOWN_TIMEOUT)
        except subprocess.TimeoutExpired:
            self.process.kill()
            self.process.wait()

    def log_file(self):
        return os.path.join(self.directory, 'railcontrol.log')

    def read_log(self):
        try:
            with open(self.log_file(), encoding='utf-8', errors='replace') as file:
                return 'Last lines of the RailControl log:\n' + ''.join(file.readlines()[-20:])
        except OSError:
            return 'No RailControl log written.'

    def remove_directory(self):
        if self.directory is not None:
            shutil.rmtree(self.directory, ignore_errors=True)
            self.directory = None


# ---------------------------------------------------------------------------
# Objects created in the empty database
# ---------------------------------------------------------------------------

# IP addresses of TEST-NET-1 (RFC 5737): reserved for documentation, never routed. So the controls of the
# tool never reach a real command station in the local network. A TCP control waits up to 3 seconds for the
# connection, so creating all controls takes some seconds.
SAMPLE_IP = '192.0.2.{0}'
# Serial controls get no serial port, so they never open a real serial device.
NO_SERIAL_PORT = ''
S88_MODULES = '0'
CS2MS2_MAIN_DEVICE = '0'

# One control of every HardwareType of DataTypes.h, created in the empty database before the crawler starts.
#   key          placeholder in the popup URLs of the image list, e.g. /?cmd=controledit&control={cs2tcp}
#   image        image name of the control edit popup in the image list (added by "list" if missing)
#   hardwaretype value of HardwareType in DataTypes.h
#   arg1..arg5   arguments of the control (see GetArgumentTypesAndHint of the hardware)
SAMPLE_CONTROLS = [
    {'key': 'virtual', 'image': 'virtual_config', 'name': 'Virtual Command Station', 'hardwaretype': 1},
    {'key': 'cs2udp', 'image': 'cs2_udp_config', 'name': 'Märklin CS2 UDP', 'hardwaretype': 2,
     'arg1': SAMPLE_IP.format(2)},
    {'key': 'm6051', 'image': 'm6051_config', 'name': 'Märklin Interface 6051', 'hardwaretype': 3,
     'arg1': NO_SERIAL_PORT, 'arg2': S88_MODULES},
    {'key': 'opendcc', 'image': 'opendcc_config', 'name': 'OpenDCC Z1', 'hardwaretype': 5,
     'arg1': NO_SERIAL_PORT, 'arg2': S88_MODULES, 'arg3': S88_MODULES, 'arg4': S88_MODULES},
    {'key': 'hsi88', 'image': 'hsi88_config', 'name': 'LDT HSI-88', 'hardwaretype': 6,
     'arg1': NO_SERIAL_PORT, 'arg2': S88_MODULES, 'arg3': S88_MODULES, 'arg4': S88_MODULES},
    {'key': 'z21', 'image': 'z21_config', 'name': 'Roco Z21', 'hardwaretype': 7,
     'arg1': SAMPLE_IP.format(7)},
    {'key': 'ccschnitte', 'image': 'ccschnitte_config', 'name': 'CC-Schnitte', 'hardwaretype': 8,
     'arg1': NO_SERIAL_PORT, 'arg2': CS2MS2_MAIN_DEVICE},
    {'key': 'ecos', 'image': 'ecos_config', 'name': 'ESU Ecos', 'hardwaretype': 9,
     'arg1': SAMPLE_IP.format(9)},
    {'key': 'cs2tcp', 'image': 'cs2_tcp_config', 'name': 'Märklin CS2 TCP', 'hardwaretype': 10,
     'arg1': SAMPLE_IP.format(10)},
    {'key': 'intellibox', 'image': 'intellibox_config', 'name': 'Uhlenbrock Intellibox', 'hardwaretype': 11,
     'arg1': NO_SERIAL_PORT, 'arg2': S88_MODULES},
    {'key': 'mastercontrol', 'image': 'mastercontrol_config', 'name': 'Tams MasterControl', 'hardwaretype': 12,
     'arg1': NO_SERIAL_PORT, 'arg2': S88_MODULES},
    {'key': 'twincenter', 'image': 'twincenter_config', 'name': 'Fleischmann TwinCenter', 'hardwaretype': 13,
     'arg1': NO_SERIAL_PORT, 'arg2': S88_MODULES},
    {'key': 'mastercontrol2', 'image': 'mastercontrol2_config', 'name': 'Tams MasterControl 2', 'hardwaretype': 14,
     'arg1': SAMPLE_IP.format(14), 'arg2': S88_MODULES},
    {'key': 'redbox', 'image': 'redbox_config', 'name': 'Tams RedBox', 'hardwaretype': 15,
     'arg1': NO_SERIAL_PORT, 'arg2': S88_MODULES},
    {'key': 'rektor', 'image': 'rektor_config', 'name': 'LoDi-Rektor', 'hardwaretype': 16,
     'arg1': SAMPLE_IP.format(16)},
    {'key': 'dr5000', 'image': 'dr5000_config', 'name': 'Digikeijs DR5000', 'hardwaretype': 17,
     'arg1': SAMPLE_IP.format(17)},
    {'key': 'cs1', 'image': 'cs1_config', 'name': 'Märklin CS1', 'hardwaretype': 18,
     'arg1': SAMPLE_IP.format(18)},
    {'key': 'dccextcp', 'image': 'dccex_tcp_config', 'name': 'DCC-EX TCP', 'hardwaretype': 19,
     'arg1': SAMPLE_IP.format(19)},
    {'key': 'dccexserial', 'image': 'dccex_serial_config', 'name': 'DCC-EX Serial', 'hardwaretype': 20,
     'arg1': NO_SERIAL_PORT},
    {'key': 'intellibox2', 'image': 'intellibox2_config', 'name': 'Uhlenbrock Intellibox II', 'hardwaretype': 21,
     'arg1': NO_SERIAL_PORT},
    {'key': 'loconet63120', 'image': 'loconet63120_config', 'name': 'Uhlenbrock Adapter 63120', 'hardwaretype': 22,
     'arg1': NO_SERIAL_PORT},
    {'key': 'loconet63820', 'image': 'loconet63820_config', 'name': 'Uhlenbrock Adapter 63820', 'hardwaretype': 23,
     'arg1': NO_SERIAL_PORT},
    {'key': 'systemcontrol7', 'image': 'systemcontrol7_config', 'name': 'KM1 System Control 7', 'hardwaretype': 24,
     'arg1': NO_SERIAL_PORT},
]
CONTROL_FIELDS = ('name', 'hardwaretype', 'arg1', 'arg2', 'arg3', 'arg4', 'arg5')
PLACEHOLDER = re.compile(r'\{(\w+)\}')

# Codes of the languages of the web UI (see languageCodes in screenshot_tool.html)
OBJECT_LANGUAGES = ('en', 'de', 'es')

# Feedbacks of a track: (en, de, es)
TRACK_FEEDBACKS = [('entry', 'Einfahrt', 'entrada'), ('braking', 'Bremsen', 'frenado'),
                   ('stop', 'Halt', 'parada'), ('exit', 'Ausfahrt', 'salida')]
SAMPLE_TRACKS = 2

# Objects of every type (except controls) per language, created in the empty database after the controls.
# Each entry is (type, [names of object 1, names of object 2, ...]), the names are (en, de, es).
# Each object has a meaningful name in its language, so the image of a language shows a name of that language.
#   - every multiple unit contains both locos of its language
#   - every track has 4 feedbacks and 1 signal (exit signal) of its language
#   - every cluster contains both tracks of its language
#   - the English layer is the default layer 1, renamed (see DEFAULT_OBJECTS), the others are created
#   - every route goes from track 1 to track 2 (automode), brakes and stops at the feedbacks of track 2
#     and sets the switch and the exit signal of track 1 at lock
# Placeholders in the popup URLs (<n> is the number of the object, omitted for the first one):
#   {<type><n>}         object of the language of the image, e.g. /?cmd=locoedit&loco={loco} or {loco2}
#   {<type><n>_<lang>}  object of a fixed language,          e.g. /?cmd=locoedit&loco={loco_de}
# The order is the creation order: referenced objects have to exist first.
SAMPLE_OBJECTS = [
    ('loco',         [('Steam locomotive', 'Dampflok', 'Locomotora de vapor'),
                      ('Diesel locomotive', 'Diesellok', 'Locomotora diésel')]),
    ('multipleunit', [('Double header', 'Doppeltraktion', 'Doble tracción')]),
    ('layer',        [('Station', 'Bahnhof', 'Estación')]),
    ('switch',       [('Entry switch', 'Einfahrweiche', 'Desvío de entrada')]),
    ('signal',       [('Exit signal track {0}'.format(track), 'Ausfahrsignal Gleis {0}'.format(track),
                       'Señal de salida vía {0}'.format(track)) for track in range(1, SAMPLE_TRACKS + 1)]),
    ('accessory',    [('Street light', 'Straßenlaterne', 'Farola')]),
    ('feedback',     [('Track {0} {1}'.format(track, en), 'Gleis {0} {1}'.format(track, de), 'Vía {0} {1}'.format(track, es))
                      for track in range(1, SAMPLE_TRACKS + 1) for en, de, es in TRACK_FEEDBACKS]),
    ('track',        [('Platform track {0}'.format(track), 'Bahnsteiggleis {0}'.format(track),
                       'Vía de andén {0}'.format(track)) for track in range(1, SAMPLE_TRACKS + 1)]),
    ('cluster',      [('Station tracks', 'Bahnhofsgleise', 'Vías de estación')]),
    ('route',        [('From track 1 to track 2', 'Von Gleis 1 nach Gleis 2', 'De vía 1 a vía 2')]),
    ('counter',      [('Counter', 'Zähler', 'Contador')]),
    ('text',         [('Welcome', 'Willkommen', 'Bienvenido')]),
]
SAMPLE_OBJECT_TYPES = [object_type for object_type, _ in SAMPLE_OBJECTS]


def sample_key(object_type, number):
    """Placeholder of the sample object with the given number (1 based): loco, loco2, loco3, ..."""
    return object_type if number == 1 else '{0}{1}'.format(object_type, number)


# placeholder (without language) -> object type
SAMPLE_KEYS = {sample_key(object_type, number): object_type
               for object_type, objects in SAMPLE_OBJECTS for number in range(1, len(objects) + 1)}
SAMPLE_OBJECT_CONTROL = 'virtual'  # key of the sample control used by locos, switches, signals, ...
PROTOCOL_NONE = 0
LAYER_DEFAULT = 1
# Objects existing by default in an empty database: (type, number, language) -> id. They are renamed instead of created.
#   - layer 1 ("Layer 1", undeletable) becomes the English layer "Station"
DEFAULT_OBJECTS = {('layer', 1, OBJECT_LANGUAGES[0]): LAYER_DEFAULT}
ROTATION_0 = 0
TRACK_TYPE_STRAIGHT = 0
VISIBLE_NO = 0
VISIBLE_YES = 1
AUTOMODE_YES = 1
# Position (1 based) of the feedbacks of a track in TRACK_FEEDBACKS
FEEDBACK_BRAKING = 2
FEEDBACK_STOP = 3
# Values of ObjectType (DataTypes.h) and of the states (DataModel/AccessoryBase.h) used in route relations
OBJECT_TYPE_SWITCH = 5
OBJECT_TYPE_SIGNAL = 8
SWITCH_STATE_STRAIGHT = 1
SIGNAL_STATE_CLEAR = 1
# Each layout object type gets its own row in the layout, each object its own column
LAYOUT_ROW = {'switch': 5, 'signal': 7, 'accessory': 9, 'feedback': 11, 'track': 13, 'route': 15, 'counter': 17, 'text': 19}
# First address of each type, each object gets its own address
FIRST_ADDRESS = {'loco': 10, 'multipleunit': 100, 'switch': 200, 'signal': 300, 'accessory': 400}
OBJECT_PARAMETER = re.compile(r'([?&])(\w+)=(\d+)')
HARDWARE_TYPE_ENUM = re.compile(r'enum HardwareType\b[^{]*\{(.*?)\};', re.DOTALL)
HARDWARE_TYPE_VALUE = re.compile(r'^\s*(HardwareType\w+)\s*=\s*(\d+)', re.MULTILINE)


def add_sample_control_rows(rows):
    """Adds a row for the edit popup of every sample control, if missing. A row without a popup URL
    (e.g. "manual") gets the URL with the placeholder. Returns the number of added rows."""
    added = 0
    by_image = {row['image']: row for row in rows}
    for control in SAMPLE_CONTROLS:
        expected = sample_control_row(control)
        row = by_image.get(control['image'])
        if row is None:
            if any(row['url'] == expected['url'] for row in rows):
                continue
            rows.append(expected)
            by_image[control['image']] = expected
            added += 1
            continue
        if not is_popup_url(row['url']):
            row['url'] = expected['url']
            row['type'] = TYPE_POPUP
            row['command'] = expected['command']
        # generated notes are kept up to date, notes written by hand are kept
        if row['notes'].startswith('controledit of'):
            row['notes'] = expected['notes']
    return added


EDIT_URL = re.compile(r'^/\?cmd=(\w+)edit(?:&(\w+)=(\d+))?$')


def use_sample_objects(rows):
    """Edit popups of a sample object type without an id or with id 0 open a new, empty object and show
    a default name. They get the placeholder of the sample object of the image language instead.
    Returns the number of changed rows."""
    changed = 0
    for row in rows:
        match = EDIT_URL.match(row['url'])
        if not match:
            continue
        object_type = match.group(1)
        if object_type not in SAMPLE_OBJECT_TYPES:
            continue
        if match.group(2) and ((match.group(2) != object_type) or (match.group(3) != '0')):
            continue
        row['url'] = '/?cmd={0}edit&{0}={{{0}}}'.format(object_type)
        changed += 1
    return changed


def check_sample_controls():
    """Warns about hardware types of DataTypes.h without a sample control (e.g. a newly added hardware)."""
    try:
        with open(os.path.join(REPO_ROOT, 'DataTypes.h'), encoding='utf-8', errors='replace') as file:
            enum = HARDWARE_TYPE_ENUM.search(file.read())
    except OSError:
        return
    if not enum:
        return
    known = {control['hardwaretype'] for control in SAMPLE_CONTROLS}
    for name, value in HARDWARE_TYPE_VALUE.findall(enum.group(1)):
        if (name != 'HardwareTypeNone') and (int(value) not in known):
            print('No sample control for {0} ({1}): add it to SAMPLE_CONTROLS in screenshot_tool.py'.format(name, value))


def sample_control_row(control):
    return {
        'image': control['image'],
        'type': TYPE_POPUP,
        'documentation': '',
        'command': 'controledit',
        'tab': '',
        'url': '/?cmd=controledit&control={' + control['key'] + '}',
        'notes': 'controledit of the sample control {0} created by the tool'.format(control['name']),
    }


def railcontrol_command(base_url, **parameters):
    url = base_url + '/?' + urllib.parse.urlencode(parameters)
    with urllib.request.urlopen(url, timeout=30) as response:
        return response.read().decode('utf-8', errors='replace')


def object_id_in_list(html, object_type, name):
    """Id of the object with the given name in the HTML of <type>list, None if not found."""
    pattern = '<td>' + re.escape(name) + r'</td>(?:<td>[^<]*</td>)*<td><button id="skip_' + object_type + r'edit_(\d+)"'
    match = re.search(pattern, html)
    return match.group(1) if match else None


def find_object_id(base_url, object_type, name):
    object_id = object_id_in_list(railcontrol_command(base_url, cmd=object_type + 'list'), object_type, name)
    if object_id is None:
        sys.exit('{0} {1} not found in {0}list'.format(object_type, name))
    return object_id


def save_object(base_url, object_type, name, object_id=0, **parameters):
    """Creates a new object (object_id 0) or changes an existing one and returns its id."""
    parameters[object_type] = object_id
    parameters['name'] = name
    text = railcontrol_command(base_url, cmd=object_type + 'save', **parameters)
    # info messages start with 'i', error messages with 'e'
    if '<html>i' not in text:
        sys.exit('Could not create {0} {1}: {2}'.format(object_type, name, text))
    return find_object_id(base_url, object_type, name)


def sample_object_parameters(object_type, number, count, index, ids):
    """Parameters of the save command of the sample object number (1 based, count objects of this type per language)
    of the language with the given index."""
    language = OBJECT_LANGUAGES[index]

    def sample_id(key):
        return ids['{0}_{1}'.format(key, language)]

    control = ids[SAMPLE_OBJECT_CONTROL]
    column = index * count + number - 1
    width = 4 if object_type == 'text' else 2
    position = {'posx': column * width, 'posy': LAYOUT_ROW.get(object_type, 0), 'posz': LAYER_DEFAULT, 'rotation': ROTATION_0}
    address = FIRST_ADDRESS.get(object_type, 0) + column
    if object_type == 'loco':
        return {'control': control, 'protocol': PROTOCOL_NONE, 'address': address, 'length': 1}
    if object_type == 'multipleunit':
        return {'control': control, 'address': address, 'length': 1,
                'slavecounter': 2, 'slave_id_1': sample_id('loco'), 'slave_id_2': sample_id('loco2')}
    if object_type == 'layer':
        return {}
    if object_type == 'track':
        # 4 feedbacks and the exit signal of this track
        feedbacks = len(TRACK_FEEDBACKS)
        parameters = dict(position, tracktype=TRACK_TYPE_STRAIGHT, length=1,
                          feedbackcounter=feedbacks, signalcounter=1, signal_id_1=sample_id(sample_key('signal', number)))
        for feedback in range(1, feedbacks + 1):
            parameters['feedback_id_{0}'.format(feedback)] = sample_id(sample_key('feedback', (number - 1) * feedbacks + feedback))
        return parameters
    if object_type == 'cluster':
        return {'trackcounter': 2, 'track_id_1': sample_id('track'), 'track_id_2': sample_id('track2')}
    if object_type in ('switch', 'accessory'):
        return dict(position, control=control, protocol=PROTOCOL_NONE, address=address)
    if object_type == 'signal':
        return dict(position, control=control, protocol=PROTOCOL_NONE, address=address, length=1)
    if object_type == 'feedback':
        return dict(position, control=control, pin=1 + column, visible=VISIBLE_YES)
    if object_type == 'route':
        # from track 1 to track 2 (only kept with automode), braking and stop at the feedbacks of track 2,
        # at lock: switch straight and exit signal of track 1 clear
        feedbacks = len(TRACK_FEEDBACKS)
        return {'visible': VISIBLE_NO, 'posx': position['posx'], 'posy': position['posy'], 'posz': LAYER_DEFAULT,
                'automode': AUTOMODE_YES, 'fromtrack': sample_id('track'), 'totrack': sample_id('track2'),
                'feedbackreduced': sample_id(sample_key('feedback', feedbacks + FEEDBACK_BRAKING)),
                'feedbackstop': sample_id(sample_key('feedback', feedbacks + FEEDBACK_STOP)),
                'relationcounteratlock': 2,
                'relation_atlock_1_type': OBJECT_TYPE_SWITCH, 'relation_atlock_1_id': sample_id('switch'),
                'relation_atlock_1_state': SWITCH_STATE_STRAIGHT,
                'relation_atlock_2_type': OBJECT_TYPE_SIGNAL, 'relation_atlock_2_id': sample_id('signal'),
                'relation_atlock_2_state': SIGNAL_STATE_CLEAR}
    if object_type == 'counter':
        return dict(position, min=0, max=10)
    if object_type == 'text':
        return dict(position, width=3)
    raise ValueError('Unknown sample object type ' + object_type)


def create_sample_objects(base_url):
    """Creates SAMPLE_CONTROLS and SAMPLE_OBJECTS and returns their ids by placeholder key
    (control key, <type><n>_<lang> for the other objects)."""
    ids = {}
    for control in SAMPLE_CONTROLS:
        parameters = {key: value for key, value in control.items() if (key in CONTROL_FIELDS) and (key != 'name')}
        ids[control['key']] = save_object(base_url, 'control', control['name'], **parameters)
    print('Created controls: ' + ', '.join('{0}={1}'.format(control['key'], ids[control['key']]) for control in SAMPLE_CONTROLS))
    created = 0
    for object_type, objects in SAMPLE_OBJECTS:
        for index, language in enumerate(OBJECT_LANGUAGES):
            for number, names in enumerate(objects, 1):
                parameters = sample_object_parameters(object_type, number, len(objects), index, ids)
                key = '{0}_{1}'.format(sample_key(object_type, number), language)
                object_id = DEFAULT_OBJECTS.get((object_type, number, language), 0)
                ids[key] = save_object(base_url, object_type, names[index], object_id, **parameters)
                created += 1
    print('Created {0} objects ({1} types in {2} languages)'.format(created, len(SAMPLE_OBJECTS), len(OBJECT_LANGUAGES)))
    return ids


def find_sample_objects(base_url, database):
    """Looks up the ids of SAMPLE_CONTROLS and SAMPLE_OBJECTS (imported from the database export) by name.
    Returns them by placeholder key like create_sample_objects."""
    lists = {}

    def object_id(object_type, name):
        if object_type not in lists:
            lists[object_type] = railcontrol_command(base_url, cmd=object_type + 'list')
        return object_id_in_list(lists[object_type], object_type, name)

    ids = {}
    missing = []
    for control in SAMPLE_CONTROLS:
        ids[control['key']] = object_id('control', control['name'])
        if ids[control['key']] is None:
            missing.append('control ' + control['name'])
    for object_type, objects in SAMPLE_OBJECTS:
        for index, language in enumerate(OBJECT_LANGUAGES):
            for number, names in enumerate(objects, 1):
                key = '{0}_{1}'.format(sample_key(object_type, number), language)
                ids[key] = object_id(object_type, names[index])
                if ids[key] is None:
                    missing.append('{0} {1}'.format(object_type, names[index]))
    if missing:
        sys.exit('Sample objects not found in {0}: {1}\nDelete {0} to recreate it.'.format(database, ', '.join(missing)))
    print('Found {0} sample controls and objects in {1}'.format(len(ids), database))
    return ids


def export_database(base_url, database):
    """Saves the database export of RailControl (same as the button in the settings popup) to the given file."""
    dump = railcontrol_command(base_url, cmd='exportdatabase')
    if not dump.startswith(EXPORT_HEADER):
        sys.exit('Could not export the database: {0}'.format(dump))
    directory = os.path.dirname(os.path.abspath(database))
    os.makedirs(directory, exist_ok=True)
    with open(database, 'w', encoding='utf-8', newline='') as file:
        file.write(dump)
    print('Database exported to {0}'.format(database))


def resolve_url(url, ids, language=None):
    """Replaces the placeholders {<key>} by the ids of the created objects. {<type>} is the object of the given
    language (code, e.g. "de"). Returns None for an unknown key."""
    def value(key):
        if key in ids:
            return ids[key]
        return ids.get('{0}_{1}'.format(key, language))
    if any(value(key) is None for key in PLACEHOLDER.findall(url)):
        return None
    return PLACEHOLDER.sub(lambda match: value(match.group(1)), url)


def url_with_placeholders(url, ids):
    """Replaces the ids of the created objects in a discovered URL by placeholders (inverse of resolve_url),
    so the URL works in every language and with every new database."""
    reverse = {}
    for key, value in ids.items():
        base, _, language = key.rpartition('_')
        if (base in SAMPLE_KEYS) and (language in OBJECT_LANGUAGES):
            reverse[(SAMPLE_KEYS[base], value)] = base
        else:
            reverse[('control', value)] = key

    def replace(match):
        placeholder = reverse.get((match.group(2), match.group(3)))
        if placeholder is None:
            return match.group(0)
        return '{0}{1}={{{2}}}'.format(match.group(1), match.group(2), placeholder)
    return OBJECT_PARAMETER.sub(replace, url)


def cygpath(option, path):
    return subprocess.check_output(['cygpath', option, path]).decode().strip()


def create_driver(arguments):
    options = Options()
    if not arguments.no_headless:
        options.add_argument('-headless')
    # Same image size on every system, independent of the display scaling (626x626 for a popup)
    options.set_preference('layout.css.devPixelsPerPx', '1.0')
    options.set_preference('browser.aboutwelcome.enabled', False)
    options.set_preference('datareporting.policy.dataSubmissionPolicyBypassNotification', True)

    service = None
    if sys.platform == 'cygwin':
        # Under Cygwin, Selenium Manager, geckodriver and Firefox are Windows programs:
        # geckodriver has to be started with a POSIX path, Firefox has to be passed with a Windows path.
        manager_arguments = ['--browser', 'firefox']
        if arguments.firefox:
            manager_arguments += ['--browser-path', cygpath('-w', arguments.firefox)]
        paths = SeleniumManager().binary_paths(manager_arguments)
        service = Service(executable_path=cygpath('-u', paths['driver_path']))
        options.binary_location = paths['browser_path']
    elif arguments.firefox:
        options.binary_location = arguments.firefox

    driver = webdriver.Firefox(options=options, service=service)
    driver.set_window_size(1400, 1000)
    driver.set_script_timeout(30 * 60)
    return driver


class Crawler:
    """Calls the functions of screenshot_tool.html (window.rc) in the browser."""

    def __init__(self, driver, base_url):
        self.driver = driver
        driver.get(base_url + '/' + CRAWLER_NAME)
        self.call('ready')

    def call(self, function, *arguments):
        script = (
            'var done = arguments[arguments.length - 1];'
            'var args = Array.prototype.slice.call(arguments, 1, arguments.length - 1);'
            'window.rc[arguments[0]].apply(null, args).then('
            '  function(result) { done({ ok: true, result: result }); },'
            '  function(error) { done({ ok: false, error: String((error && error.message) || error) }); });'
        )
        response = self.driver.execute_async_script(script, function, *arguments)
        if not response['ok']:
            raise RuntimeError('rc.{0} failed: {1}'.format(function, response['error']))
        return response['result']

    def save_element(self, element_id, file_name):
        directory = os.path.dirname(file_name)
        if directory:
            os.makedirs(directory, exist_ok=True)
        self.driver.switch_to.frame('frame')
        try:
            png = self.driver.find_element(By.ID, element_id).screenshot_as_png
        finally:
            self.driver.switch_to.default_content()
        with open(file_name, 'wb') as file:
            file.write(png)


def with_crawler(arguments, function):
    """Starts an own RailControl and Firefox, calls function(crawler) and stops both.
    RailControl imports the database export arguments.database if it exists. Otherwise it starts with an empty
    database, the sample objects are created and the database is exported to arguments.database."""
    import_selenium()
    database = arguments.database
    use_import = os.path.isfile(database)
    railcontrol = RailControlInstance(arguments.railcontrol, database if use_import else None)
    base_url = railcontrol.start()
    try:
        if use_import:
            arguments.object_ids = find_sample_objects(base_url, database)
        else:
            arguments.object_ids = create_sample_objects(base_url)
            export_database(base_url, database)
        return with_running_railcontrol(arguments, base_url, function)
    finally:
        railcontrol.stop()


def with_running_railcontrol(arguments, base_url, function):
    # RailControl is started within the repository, so it serves <repository>/html
    crawler_target = os.path.join(REPO_ROOT, 'html', CRAWLER_NAME)
    shutil.copyfile(os.path.join(SCRIPT_DIR, CRAWLER_NAME), crawler_target)
    driver = None
    try:
        driver = create_driver(arguments)
        return function(Crawler(driver, base_url))
    finally:
        if driver is not None:
            driver.quit()
        try:
            os.remove(crawler_target)
        except OSError:
            pass


# ---------------------------------------------------------------------------
# list
# ---------------------------------------------------------------------------

def generate_list(arguments, crawler):
    discovered = [{'type': TYPE_POPUP, 'command': entry['command'], 'tab': entry['tab'],
                   'url': url_with_placeholders(entry['url'], arguments.object_ids)}
                  for entry in crawler.call('discover', arguments.depth)]
    discovered += [{'type': TYPE_BUTTON, 'command': entry['command'], 'tab': '', 'url': ''}
                   for entry in crawler.call('buttons')]
    rows = read_list(arguments.list)

    discovered_by_key = {}
    for entry in discovered:
        discovered_by_key.setdefault(row_key(entry), entry)

    known_keys = set()
    filled = 0
    for row in rows:
        key = row_key(row)
        known_keys.add(key)
        if (row['type'] == TYPE_POPUP) and (row['url'] == '') and (key in discovered_by_key):
            row['url'] = discovered_by_key[key]['url']
            filled += 1

    added = 0
    for entry in discovered:
        key = row_key(entry)
        if key in known_keys:
            continue
        known_keys.add(key)
        if entry['type'] == TYPE_BUTTON:
            image = default_button_name(entry['command'])
        else:
            image = default_image_name(entry['command'], entry['tab'])
        image = unique_image_name(image, rows)
        excluded = EXCLUDED_BY_DEFAULT.search(image) or EXCLUDED_BY_DEFAULT.search(entry['command'])
        rows.append({
            'image': image,
            'type': entry['type'],
            'documentation': DOC_EXCLUDED if excluded else '',
            'command': entry['command'],
            'tab': entry['tab'],
            'url': entry['url'],
            'notes': '',
        })
        added += 1

    missing = [row for row in rows
               if (row['type'] in (TYPE_POPUP, TYPE_BUTTON)) and row['command']
               and (row_key(row) not in discovered_by_key) and (row['url'] != 'manual')]

    add_sample_control_rows(rows)
    use_sample_objects(rows)
    suggestions, unreferenced = update_documentation(rows, arguments.doc_dir)
    write_list(arguments.list, rows)
    print('{0} popup states and buttons discovered, {1} URLs filled in, {2} rows added, {3} rows in {4}'.format(
        len(discovered), filled, added, len(rows), arguments.list))
    for row in missing:
        print('Not found in the web UI: {0} (type={1}, command={2}, tab={3})'.format(row['image'], row['type'], row['command'], row['tab']))
    report_documentation(rows, suggestions, unreferenced)


# ---------------------------------------------------------------------------
# check
# ---------------------------------------------------------------------------

def check_list(arguments):
    rows = read_list(arguments.list)
    if not rows:
        sys.exit('Image list {0} is empty or does not exist. Run "list" first.'.format(arguments.list))
    added = add_sample_control_rows(rows)
    changed = use_sample_objects(rows)
    check_sample_controls()
    suggestions, unreferenced = update_documentation(rows, arguments.doc_dir)
    write_list(arguments.list, rows)
    print('{0} rows added for sample controls, {1} URLs changed to sample objects, {2} rows in {3}'.format(
        added, changed, len(rows), arguments.list))
    report_documentation(rows, suggestions, unreferenced)


# ---------------------------------------------------------------------------
# images
# ---------------------------------------------------------------------------

def select_languages(requested, available, current):
    if requested == 'current':
        return [language for language in available if language['key'] == current]
    if requested == 'all':
        return available
    selected = []
    for item in [item.strip() for item in requested.split(',') if item.strip()]:
        matches = [language for language in available if item in (language['key'], language['code'])]
        if not matches:
            sys.exit('Unknown language: {0}. Available: {1}'.format(
                item, ', '.join('{0}={1}'.format(language['key'], language['code']) for language in available)))
        selected += matches
    return selected


def output_file(out_dir, pattern, **values):
    return os.path.join(out_dir, *pattern.format(**values).split('/'))


def generate_button_images(arguments, crawler, rows, failed):
    count = 0
    try:
        for row in rows:
            file_name = output_file(arguments.out_dir, arguments.button_name, image=row['image'], command=row['command'])
            element_id = 'skip_' + row['command']
            if not crawler.call('showButton', element_id):
                failed.append(row['image'])
                print('FAILED  ' + file_name)
                continue
            crawler.save_element(element_id, file_name)
            count += 1
            print('created ' + file_name)
    finally:
        crawler.call('restoreButtons')
    return count


def generate_popup_images(arguments, crawler, rows, failed):
    info = crawler.call('languages')
    original = info['current']
    languages = select_languages(arguments.languages, info['languages'], original)

    count = 0
    current = original
    try:
        for language in languages:
            if language['key'] != current:
                crawler.call('setLanguage', language['key'])
                current = language['key']
            for row in rows:
                file_name = output_file(arguments.out_dir, arguments.name,
                                        lang=language['code'], image=row['image'], command=row['command'], tab=row['tab'])
                url = resolve_url(row['url'], arguments.object_ids, language['code'])
                if url is None:
                    failed.append('{0} ({1})'.format(row['image'], language['code']))
                    print('FAILED  {0} (unknown placeholder in {1})'.format(file_name, row['url']))
                    continue
                if not crawler.call('show', url, row['tab'], arguments.settle):
                    failed.append('{0} ({1})'.format(row['image'], language['code']))
                    print('FAILED  ' + file_name)
                    continue
                crawler.save_element('popup', file_name)
                crawler.call('close')
                count += 1
                print('created ' + file_name)
    finally:
        if current != original:
            crawler.call('setLanguage', original)
    return count


def generate_images(arguments, crawler):
    rows = read_list(arguments.list)
    if arguments.filter:
        pattern = re.compile(arguments.filter)
        rows = [row for row in rows if pattern.search(row['image'])]
    if not arguments.include_excluded:
        excluded = [row for row in rows if row['documentation'] == DOC_EXCLUDED]
        if excluded:
            print('{0} rows marked as "{1}" skipped (use --include-excluded to create them)'.format(len(excluded), DOC_EXCLUDED))
        rows = [row for row in rows if row['documentation'] != DOC_EXCLUDED]
    popup_rows = [row for row in rows if (row['type'] == TYPE_POPUP) and is_popup_url(row['url'])]
    button_rows = [row for row in rows if (row['type'] == TYPE_BUTTON) and row['command']]
    if arguments.type == TYPE_POPUP:
        button_rows = []
    elif arguments.type == TYPE_BUTTON:
        popup_rows = []
    if (not popup_rows) and (not button_rows):
        sys.exit('No images to create. Run "list" first or check --filter, --type and --include-excluded.')

    failed = []
    count = 0
    if button_rows:
        count += generate_button_images(arguments, crawler, button_rows, failed)
    if popup_rows:
        count += generate_popup_images(arguments, crawler, popup_rows, failed)

    print('{0} images created in {1}'.format(count, arguments.out_dir))
    if failed:
        print('{0} images failed: {1}'.format(len(failed), ', '.join(failed)))


# ---------------------------------------------------------------------------

def main():
    arguments = parse_arguments()
    start = time.time()
    if arguments.action == 'list':
        with_crawler(arguments, lambda crawler: generate_list(arguments, crawler))
    elif arguments.action == 'check':
        check_list(arguments)
    else:
        with_crawler(arguments, lambda crawler: generate_images(arguments, crawler))
    print('Duration: {0:.0f} s'.format(time.time() - start))


if __name__ == '__main__':
    main()

# Tests with a prepared database (tests/data/example.sqlite, see tests/data/make_example_db.py)

import hashlib

import pytest

import helpers
from helpers import DATA_DIR

EXAMPLE_DB = 'example.sqlite'


def file_hash(path) -> str:
    return hashlib.sha256(path.read_bytes()).hexdigest()


@pytest.mark.database(EXAMPLE_DB)
def test_prepared_database_is_loaded(service):
    for name in ('TGV', 'ICE', 'FLIRT'):
        assert helpers.is_listed(service, 'loco', name), f'loco "{name}" missing'
    for name in ('Gebirge', 'Flachland'):
        assert helpers.is_listed(service, 'layer', name), f'layer "{name}" missing'
    for name in ('Virtual 1', 'Virtual 2'):
        assert helpers.is_listed(service, 'control', name), f'control "{name}" missing'


@pytest.mark.database(EXAMPLE_DB)
def test_prepared_database_is_not_changed(service):
    original = file_hash(DATA_DIR / EXAMPLE_DB)

    # change the database of the test
    control = helpers.find_id(service, 'control', 'Virtual 1')
    helpers.save(service, 'loco', helpers.ENGLISH,
        control=control, protocol=helpers.PROTOCOL_NONE, address=99, length=1)
    assert helpers.is_listed(service, 'loco', helpers.NAMES['loco'][helpers.ENGLISH])

    # the prepared database must not be changed
    assert file_hash(DATA_DIR / EXAMPLE_DB) == original


def test_without_marker_database_is_empty(service):
    for name in ('TGV', 'ICE', 'FLIRT'):
        assert not helpers.is_listed(service, 'loco', name), f'loco "{name}" must not exist'

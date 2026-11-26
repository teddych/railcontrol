"""
Exports a RailControl database to an SQL file that contains everything
(CREATE TABLE and INSERT statements) to rebuild the database.

The output is sorted (tables in a fixed order, rows by primary key, e.g.
objects by objecttype and objectid), so that the SQL file is stable and
changes are easy to review with git diff.

Usage (from the repository root):
    python3 tests/data/export_example_sql.py [source.sqlite] [target.sql]

Defaults:
    source: railcontrol.sqlite (repository root)
    target: tests/data/example.sql

Afterwards the tests rebuild tests/data/example.sqlite from tests/data/example.sql
(see build_example_database() in tests/conftest.py).
"""

import sqlite3
import sys
from pathlib import Path

DATA_DIR = Path(__file__).resolve().parent
REPOSITORY_DIR = DATA_DIR.parent.parent
DEFAULT_SOURCE = REPOSITORY_DIR / 'railcontrol.sqlite'
DEFAULT_TARGET = DATA_DIR / 'example.sql'

# tables in this order first, all other tables afterwards (alphabetically)
TABLE_ORDER = ('settings', 'hardware', 'objects', 'relations')

# see enum ObjectType in DataTypes.h
OBJECT_TYPES = {
    0: 'None',
    1: 'Loco',
    2: 'Track',
    3: 'Feedback',
    4: 'Accessory',
    5: 'Switch',
    6: 'Route',
    7: 'Layer',
    8: 'Signal',
    9: 'Cluster',
    10: 'TimeTable',
    11: 'Text',
    12: 'Pause',
    13: 'MultipleUnit',
    14: 'Booster',
    15: 'Counter',
}


def sql_literal(value) -> str:
    if value is None:
        return 'NULL'
    if isinstance(value, (int, float)):
        return repr(value)
    if isinstance(value, bytes):
        return "X'" + value.hex() + "'"
    return "'" + str(value).replace("'", "''") + "'"


def sorted_tables(con) -> list:
    tables = [row[0] for row in con.execute(
        "SELECT name FROM sqlite_master WHERE type = 'table' AND name NOT LIKE 'sqlite_%'")]
    first = [table for table in TABLE_ORDER if table in tables]
    rest = sorted(table for table in tables if table not in TABLE_ORDER)
    return first + rest


def order_columns(con, table: str) -> list:
    """Primary key columns in key order, if there is no primary key all columns."""
    info = list(con.execute(f'PRAGMA table_info("{table}")'))
    pk = [row[1] for row in sorted(info, key=lambda row: row[5]) if row[5] > 0]
    return pk if pk else [row[1] for row in info]


def export(source: Path, target: Path):
    # read only, so that a running RailControl is not disturbed
    con = sqlite3.connect(f'file:{source}?mode=ro', uri=True)
    lines = [
        f'-- RailControl database, exported from {source.name}',
        '-- created by tests/data/export_example_sql.py, sorted by table and primary key',
        '',
        'BEGIN TRANSACTION;',
    ]

    for table in sorted_tables(con):
        create = con.execute("SELECT sql FROM sqlite_master WHERE type = 'table' AND name = ?", (table,)).fetchone()[0]
        columns = [row[1] for row in con.execute(f'PRAGMA table_info("{table}")')]
        column_list = ', '.join(columns)
        order = ', '.join(f'"{column}"' for column in order_columns(con, table))

        lines.append('')
        lines.append(f'-- table {table}')
        lines.append(create + ';')

        last_object_type = None
        for row in con.execute(f'SELECT {column_list} FROM "{table}" ORDER BY {order}'):
            if table == 'objects':
                object_type = row[columns.index('objecttype')]
                if object_type != last_object_type:
                    lines.append(f'-- objecttype {object_type}: {OBJECT_TYPES.get(object_type, "unknown")}')
                    last_object_type = object_type
            values = ', '.join(sql_literal(value) for value in row)
            lines.append(f'INSERT INTO {table} ({column_list}) VALUES ({values});')

    # indexes, triggers and views (if any)
    for (sql,) in con.execute(
            "SELECT sql FROM sqlite_master WHERE type IN ('index', 'trigger', 'view') AND sql IS NOT NULL ORDER BY type, name"):
        lines.append('')
        lines.append(sql + ';')

    lines.append('')
    lines.append('COMMIT;')
    con.close()

    target.write_text('\n'.join(lines) + '\n', encoding='utf-8', newline='\n')
    print(f'Exported {source} to {target}')


def main():
    source = Path(sys.argv[1]) if len(sys.argv) > 1 else DEFAULT_SOURCE
    target = Path(sys.argv[2]) if len(sys.argv) > 2 else DEFAULT_TARGET
    if not source.is_file():
        sys.exit(f'Database {source} does not exist')
    export(source, target)


if __name__ == '__main__':
    main()

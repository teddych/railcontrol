# Creates one object of every type per language (English, German, Spanish),
# checks that the names (including non ASCII characters) are stored correctly
# and deletes them again.

import helpers


def test_create_and_delete_objects_in_all_languages(service):
    helpers.create_all_objects(service)

    # all objects must be listed with their exact names
    for object_type, names in helpers.NAMES.items():
        for name in names:
            assert helpers.is_listed(service, object_type, name), f'{object_type} "{name}" missing in {object_type}list'

    helpers.delete_all_objects(service)

    # no created object must be left
    for object_type, names in helpers.NAMES.items():
        for name in names:
            assert not helpers.is_listed(service, object_type, name), f'{object_type} "{name}" still in {object_type}list'


def test_objects_fixture(objects):
    # the fixture 'objects' has already created all objects
    service, ids = objects
    for object_type, names in helpers.NAMES.items():
        for language, name in enumerate(names):
            assert helpers.find_id(service, object_type, name) == ids[object_type][language]

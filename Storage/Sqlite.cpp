/*
RailControl - Model Railway Control Software

Copyright (c) 2017-2026 by Teddy / Dominik Mahrer - www.railcontrol.org

RailControl is free software; you can redistribute it and/or modify it
under the terms of the GNU General Public License as published by the
Free Software Foundation; either version 3, or (at your option) any
later version.

RailControl is distributed in the hope that it will be useful, but
WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
See the GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with RailControl; see the file LICENCE. If not see
<http://www.gnu.org/licenses/>.
*/

#include <ctime>
#include <fstream>
#include <iomanip>
#include <map>
#include <sstream>
#include <string>

#include "Languages.h"
#include "Storage/Sqlite.h"
#include "Utils/Integer.h"

using DataModel::Accessory;
using DataModel::Track;
using DataModel::Feedback;
using DataModel::Loco;
using DataModel::Switch;
using Hardware::HardwareParams;
using std::map;
using std::string;
using std::vector;
using std::to_string;

namespace Storage
{
	SQLite::SQLite(const StorageParams* params)
	:	filename(params->filename),
		logger(Logger::Logger::GetLogger("SQLite")),
		keepBackups(params->keepBackups)
	{
		Utils::Utils::RemoveOldBackupFiles (logger, filename, keepBackups);
		logger->Info(Languages::TextOpeningSQLite, filename);
		const int rc = sqlite3_open(filename.c_str(), &db);
		if (rc)
		{
			logger->Error(Languages::TextUnableToOpenSQLite, sqlite3_errmsg(db));
			sqlite3_close(db);
			db = nullptr;
			return;
		}

		// check if needed tables exist
		map<string, bool> tablenames;
		const char* const query = "SELECT name FROM sqlite_master WHERE type='table' ORDER BY name;";
		bool ret = Execute(query, CallbackListTables, &tablenames);
		if (!ret)
		{
			return;
		}

		// create hardware table if needed
		if (tablenames["hardware"] == false)
		{
			const bool ret = CreateTableHardware();
			if (!ret)
			{
				return;
			}
		}

		// create objects table if needed
		if (tablenames["objects"] == false)
		{
			const bool ret = CreateTableObjects();
			if (!ret)
			{
				return;
			}
		}

		// create relations table if needed
		const string tableNameRelations = "relations";
		if (tablenames[tableNameRelations] == true)
		{
			ret = CheckTableRelations();
		}
		else
		{
			ret = CreateTableRelations(tableNameRelations);
		}
		if (!ret)
		{
			return;
		}

		// create settings table if needed
		if (tablenames["settings"] == false)
		{
			const bool ret = CreateTableSettings();
			if (!ret)
			{
				return;
			}
		}
	}


	SQLite::~SQLite()
	{
		if (!db)
		{
			return;
		}

		logger->Info(Languages::TextClosingSQLite);
		sqlite3_close(db);
		db = nullptr;

		if (keepBackups == 0)
		{
			return;
		}
		Utils::Utils::CopyFile(logger, filename, filename + "." + std::to_string(std::time(nullptr)));
	}

	int SQLite::CallbackListTables(void* v, int argc, char **argv, __attribute__((unused)) char **colName)
	{
		map<string, bool>* const tablenames = static_cast<map<string, bool>*>(v);
		if (argc != 1)
		{
			return 0;
		}
		(*tablenames)[argv[0]] = true;
		return 0;
	}

	bool SQLite::DropTable(const string table)
	{
		logger->Info(Languages::TextDroppingTable, table);
		const string query = "DROP TABLE " + table + ";";
		return Execute(query);
	}

	bool SQLite::CreateTableHardware()
	{
		logger->Info(Languages::TextCreatingTable, "hardware");
		const string query = "CREATE TABLE hardware ("
			"controlid UNSIGNED TINYINT,"
			" hardwaretype UNSIGNED TINYINT,"
			" name VARCHAR(50),"
			" arg1 VARCHAR(255),"
			" arg2 VARCHAR(255),"
			" arg3 VARCHAR(255),"
			" arg4 VARCHAR(255),"
			" arg5 VARCHAR(255),"
			"PRIMARY KEY (controlid));";
		return Execute(query);
	}

	bool SQLite::CreateTableObjects()
	{
		logger->Info(Languages::TextCreatingTable, "objects");
		const char* const query = "CREATE TABLE objects ("
			"objecttype UNSIGNED TINYINT, "
			"objectid UNSIGNED SHORTINT, "
			"name VARCHAR(50), "
			"object SHORTTEXT,"
			"PRIMARY KEY (objecttype, objectid));";
		return Execute(query);
	}

	bool SQLite::CreateTableRelations(const string& name)
	{
		logger->Info(Languages::TextCreatingTable, name);
		const string query = "CREATE TABLE " + name + " ("
			"type UNSIGNED TINYINT, "
			"objectid1 UNSIGNED SHORTINT, "
			"objecttype2 UNSIGNED TINYINT, "
			"objectid2 UNSIGNED SHORTINT, "
			"priority UNSIGNED TINYINT, "
			"relation SHORTTEXT,"
			"PRIMARY KEY (type, objectid1, objecttype2, objectid2, priority));";
		return Execute(query);
	}

	bool SQLite::CreateTableSettings()
	{
		logger->Info(Languages::TextCreatingTable, "settings");
		const char* const query =  "CREATE TABLE settings ("
			"key TINYTEXT, "
			"value SHORTTEXT,"
			"PRIMARY KEY (key));";
		return Execute(query);
	}

	struct TableInfo
	{
		public:
			int cid;
			string name;
			string type;
			bool notNull;
			bool defaultNull;
			string defaultValue;
			int primaryKey;
	};

	bool SQLite::CheckTableRelations()
	{
		vector<TableInfo> tableInfos;
		string query = "PRAGMA table_info('relations');";
		bool ret = Execute(query, CallbackTableInfo, &tableInfos);
		if (!ret)
		{
			return false;
		}

		const string name = "relations";
		if (tableInfos.size() != 6)
		{
			return DropTable(name) && CreateTableRelations(name);
		}

		if (tableInfos[0].name.compare("type") != 0)
		{
			return UpdateTableRelations1();
		}

		// FIXME: simple check, extend with check if each object really exists
		query = "DELETE FROM relations WHERE objectid1 like 0;";
		ret = Execute(query);
		if (!ret)
		{
			return false;
		}

		logger->Info(Languages::TextIsUpToDate, name);
		return true;
	}

	bool SQLite::UpdateTableRelations1()
	{
		const string tableName = "relations";
		const string tempTableName = "relations_temp";
		bool ret = CreateTableRelations(tempTableName);
		if (!ret)
		{
			return false;
		}
		logger->Info(Languages::TextCopyingFromTo, tableName, tempTableName);
		const string query = "INSERT INTO " + tempTableName + " SELECT objecttype1 * 8, objectid1, objecttype2, objectid2, priority, relation FROM " + tableName + ";";
		ret = Execute(query);
		if (!ret)
		{
			return false;
		}
		ret = DropTable(tableName);
		if (!ret)
		{
			return false;
		}
		logger->Info(Languages::TextRenamingFromTo, tempTableName, tableName);
		return RenameTable(tempTableName, tableName);
	}

	bool SQLite::RenameTable(const string& oldName, const string& newName)
	{
		const string query = "ALTER TABLE " + oldName + " RENAME TO " + newName + ";";
		return Execute(query);
	}

	int SQLite::CallbackTableInfo(void* v, int argc, char **argv, __attribute__((unused)) char **colName)
	{
		vector<TableInfo>* const tableInfos = static_cast<vector<TableInfo>*>(v);
		if (argc != 6)
		{
			return 0;
		}
		TableInfo tableInfo;
		tableInfo.cid = Utils::Integer::StringToInteger(argv[0]);
		tableInfo.name = argv[1];
		tableInfo.type = argv[2];
		tableInfo.notNull = Utils::Integer::StringToInteger(argv[3]) > 0;
		tableInfo.defaultNull = argv[4] == nullptr;
		tableInfo.defaultValue = argv[4] != nullptr ? argv[4] : "";
		tableInfo.primaryKey = Utils::Integer::StringToInteger(argv[5]);
		tableInfos->push_back(tableInfo);
		return 0;
	}

	void SQLite::SaveHardwareParams(const Hardware::HardwareParams& hardwareParams)
	{
		const string query = "INSERT OR REPLACE INTO hardware VALUES ("
			+ to_string(hardwareParams.GetControlID()) + ", "
			+ to_string(hardwareParams.GetHardwareType()) + ", '"
			+ EscapeString(hardwareParams.GetName()) + "', '"
			+ EscapeString(hardwareParams.GetArg1()) + "', '"
			+ EscapeString(hardwareParams.GetArg2()) + "', '"
			+ EscapeString(hardwareParams.GetArg3()) + "', '"
			+ EscapeString(hardwareParams.GetArg4()) + "', '"
			+ EscapeString(hardwareParams.GetArg5()) + "');";
		Execute(query);
	}

	void SQLite::AllHardwareParams(std::map<ControlID, Hardware::HardwareParams*>& hardwareParams)
	{
		const char* const query = "SELECT controlid, hardwaretype, name, arg1, arg2, arg3, arg4, arg5 FROM hardware ORDER BY controlid;";
		Execute(query, CallbackAllHardwareParams, &hardwareParams);
	}

	// callback read hardwareparams
	int SQLite::CallbackAllHardwareParams(void* v, int argc, char **argv, __attribute__((unused)) char **colName)
	{
		map<ControlID,HardwareParams*>* const hardwareParams = static_cast<map<ControlID,HardwareParams*>*>(v);
		if (argc != 8)
		{
			return 0;
		}
		const ControlID controlID = Utils::Integer::StringToInteger(argv[0]);

		HardwareParams* const params = new HardwareParams(controlID, static_cast<HardwareType>(Utils::Integer::StringToInteger(argv[1])), argv[2], argv[3], argv[4], argv[5], argv[6], argv[7]);
		(*hardwareParams)[controlID] = params;
		return 0;
	}

	// delete control
	void SQLite::DeleteHardwareParams(const ControlID controlID)
	{
		const string query = "DELETE FROM hardware WHERE controlid = " + to_string(controlID) + ";";
		Execute(query);
	}

	// save DataModel object
	void SQLite::SaveObject(const ObjectType objectType, const ObjectID objectID, const std::string& name, const std::string& object)
	{
		const string query = "INSERT OR REPLACE INTO objects (objecttype, objectid, name, object) VALUES ("
			+ to_string(objectType) + ", "
			+ to_string(objectID) + ", '"
			+ EscapeString(name) + "', '"
			+ EscapeString(object) + "');";
		Execute(query);
	}

	// delete DataModel object
	void SQLite::DeleteObject(const ObjectType objectType, const ObjectID objectID)
	{
		const string query = "DELETE FROM objects WHERE objecttype = " + to_string(objectType)
			+ " AND objectid = " + to_string(objectID) + ";";
		Execute(query);
	}

	// read DataModel objects
	void SQLite::ObjectsOfType(const ObjectType objectType, vector<string>& objects)
	{
		const string query = "SELECT object FROM objects WHERE objecttype = " + to_string(objectType) + " ORDER BY objectid;";
		Execute(query, CallbackStringVector, &objects);
	}

	// save DataModel relation
	void SQLite::SaveRelation(const DataModel::Relation::RelationType type, const ObjectID objectID1, const ObjectType objectType2, const ObjectID objectID2, const Priority priority, const std::string& relation)
	{
		const string query = "INSERT OR REPLACE INTO relations (type, objectid1, objecttype2, objectid2, priority, relation) VALUES ("
			+ to_string(type) + ", "
			+ to_string(objectID1) + ", "
			+ to_string(objectType2) + ", "
			+ to_string(objectID2) + ", "
			+ to_string(priority) + ", '"
			+ EscapeString(relation) + "');";
		Execute(query);
	}

	// delete DataModel relation
	void SQLite::DeleteRelationsFrom(const DataModel::Relation::RelationType type, const ObjectID objectID)
	{
		const string query = "DELETE FROM relations WHERE type = " + to_string(type)
			+ " AND objectid1 = " + to_string(objectID) + ";";
		Execute(query);
	}

	// delete DataModel relation
	void SQLite::DeleteRelationsTo(const ObjectType objectType, const ObjectID objectID)
	{
		const string query = "DELETE FROM relations WHERE objecttype2 = " + to_string(objectType)
			+ " AND objectid2 = " + to_string(objectID) + ";";
		Execute(query);
	}

	// read DataModel relations
	void SQLite::RelationsFrom(const DataModel::Relation::RelationType type, const ObjectID objectID, vector<string>& relations)
	{
		const string query = "SELECT relation FROM relations WHERE type = " + to_string(type)
			+ " AND objectid1 = " + to_string(objectID) + " ORDER BY priority ASC;";
		Execute(query, CallbackStringVector, &relations);
	}

	// read DataModel relations
	void SQLite::RelationsTo(const ObjectType objectType, const ObjectID objectID, vector<string>& relations)
	{
		const string query = "SELECT relation FROM relations WHERE objecttype2 = " + to_string(objectType)
			+ " AND objectid2 = " + to_string(objectID) + ";";
		Execute(query, CallbackStringVector, &relations);
	}

	void SQLite::SaveSetting(const string& key, const string& value)
	{
		Execute("INSERT OR REPLACE INTO settings (key, value) values ('" + EscapeString(key) + "', '" + EscapeString(value) + "');");
	}

	string SQLite::GetSetting(const string& key)
	{
		vector<string> values;
		const string query = "SELECT value FROM settings WHERE key = '" + EscapeString(key) + "';";
		const bool ret = Execute(query, CallbackStringVector, &values);
		if (ret == false || values.size() == 0)
		{
			return "";
		}

		return values[0];
	}

	// callback read all DataModel objects/relations
	int SQLite::CallbackStringVector(void* v, int argc, char **argv, __attribute__((unused)) char **colName)
	{
		vector<string>* const objects = static_cast<vector<string>*>(v);
		if (argc != 1)
		{
			return 0;
		}
		objects->push_back(argv[0]);
		return 0;
	}

	void SQLite::StartTransaction()
	{
		Execute("BEGIN TRANSACTION;");
	}

	void SQLite::CommitTransaction()
	{
		Execute("COMMIT;");
	}

	bool SQLite::Execute(const char* query, sqlite3_callback callback = nullptr, void* result = nullptr)
	{
		if (!db)
		{
			return false;
		}

		char* dbError = nullptr;
		const int rc = sqlite3_exec(db, query, callback, result, &dbError);
		if (rc == SQLITE_OK)
		{
			const int affected = sqlite3_changes(db);

			if (affected)
			{
				logger->Debug(Languages::TextQueryAffected, query, affected);
			}
			else
			{
				logger->Debug(Languages::TextQuery, query);
			}
			return true;
		}

		logger->Error(Languages::TextSQLiteErrorQuery, dbError, query);
		sqlite3_free(dbError);
		return false;
	}

	string SQLite::EscapeString(const string& input)
	{
		string output;
		for (size_t i = 0; i < input.size(); ++i)
		{
			if (input[i] == '\'')
			{
				output += "'";
			}
			output += input[i];
		}
		return output;
	}

	static const char* const ExportedTables[] = { "hardware", "objects", "relations", "settings" };
	static const char* const ExportHeader = "-- RailControl database export";

	bool SQLite::IsExportedTable(const string& table)
	{
		for (const char* const exportedTable : ExportedTables)
		{
			if (table.compare(exportedTable) == 0)
			{
				return true;
			}
		}
		return false;
	}

	bool SQLite::IsDatabaseEmpty()
	{
		for (const char* const table : ExportedTables)
		{
			vector<string> values;
			const bool ret = Execute(string("SELECT COUNT(*) FROM ") + table + ";", CallbackStringVector, &values);
			if ((!ret) || (values.size() != 1))
			{
				// in case of doubt the database is not empty
				return false;
			}
			if (Utils::Integer::StringToInteger(values[0], 0) != 0)
			{
				return false;
			}
		}
		return true;
	}

	bool SQLite::ExportDump(string& dump)
	{
		if (!db)
		{
			return false;
		}

		// order of the rows in the export for each table
		static const char* const ExportOrder[] =
		{
			"controlid",
			"objecttype, objectid",
			"type, objectid1, objecttype2, objectid2, priority",
			"key"
		};

		dump = string(ExportHeader) + "\n";
		dump += "-- Timestamp: " + to_string(std::time(nullptr)) + "\n";
		const size_t numberOfTables = sizeof(ExportedTables) / sizeof(ExportedTables[0]);
		for (size_t table = 0; table < numberOfTables; ++table)
		{
			const bool ret = ExportTable(ExportedTables[table], ExportOrder[table], dump);
			if (!ret)
			{
				return false;
			}
		}
		return true;
	}

	bool SQLite::ExportTable(const string& table, const string& order, string& dump)
	{
		const string query = "SELECT * FROM " + table + " ORDER BY " + order + ";";
		sqlite3_stmt* statement = nullptr;
		int rc = sqlite3_prepare_v2(db, query.c_str(), -1, &statement, nullptr);
		if (rc != SQLITE_OK)
		{
			logger->Error(Languages::TextSQLiteErrorQuery, sqlite3_errmsg(db), query);
			sqlite3_finalize(statement);
			return false;
		}

		const int columns = sqlite3_column_count(statement);
		string insert = "INSERT INTO " + table + " (";
		for (int column = 0; column < columns; ++column)
		{
			if (column > 0)
			{
				insert += ", ";
			}
			insert += sqlite3_column_name(statement, column);
		}
		insert += ") VALUES (";

		dump += "\n-- Table " + table + "\n";
		while (true)
		{
			rc = sqlite3_step(statement);
			if (rc == SQLITE_DONE)
			{
				break;
			}
			if (rc != SQLITE_ROW)
			{
				logger->Error(Languages::TextSQLiteErrorQuery, sqlite3_errmsg(db), query);
				sqlite3_finalize(statement);
				return false;
			}

			dump += insert;
			for (int column = 0; column < columns; ++column)
			{
				if (column > 0)
				{
					dump += ", ";
				}
				switch (sqlite3_column_type(statement, column))
				{
					case SQLITE_NULL:
						dump += "NULL";
						break;

					case SQLITE_INTEGER:
						dump += to_string(sqlite3_column_int64(statement, column));
						break;

					case SQLITE_FLOAT:
					{
						std::ostringstream stream;
						stream << std::setprecision(17) << sqlite3_column_double(statement, column);
						dump += stream.str();
						break;
					}

					case SQLITE_BLOB:
					{
						const unsigned char* const blob = static_cast<const unsigned char*>(sqlite3_column_blob(statement, column));
						const int size = sqlite3_column_bytes(statement, column);
						std::ostringstream stream;
						stream << "X'" << std::hex << std::setfill('0');
						for (int i = 0; i < size; ++i)
						{
							stream << std::setw(2) << static_cast<unsigned int>(blob[i]);
						}
						stream << "'";
						dump += stream.str();
						break;
					}

					case SQLITE_TEXT:
					default:
					{
						const char* const text = reinterpret_cast<const char*>(sqlite3_column_text(statement, column));
						const int size = sqlite3_column_bytes(statement, column);
						dump += "'" + EscapeString(text == nullptr ? string() : string(text, size)) + "'";
						break;
					}
				}
			}
			dump += ");\n";
		}
		sqlite3_finalize(statement);
		return true;
	}

	int SQLite::AuthorizerImport(__attribute__((unused)) void* data,
		int action,
		const char* argument1,
		__attribute__((unused)) const char* argument2,
		__attribute__((unused)) const char* database,
		__attribute__((unused)) const char* trigger)
	{
		// Only INSERT statements into the RailControl tables are allowed while importing
		if ((action != SQLITE_INSERT) || (argument1 == nullptr))
		{
			return SQLITE_DENY;
		}
		return IsExportedTable(argument1) ? SQLITE_OK : SQLITE_DENY;
	}

	bool SQLite::ImportFile(const string& importFileName)
	{
		if (!db)
		{
			logger->Error(Languages::TextUnableToImportDatabase, importFileName, filename);
			return false;
		}

		logger->Info(Languages::TextImportingDatabase, importFileName);

		std::ifstream importFile(importFileName, std::ios::in | std::ios::binary);
		if (!importFile.is_open())
		{
			logger->Error(Languages::TextUnableToOpenFile, importFileName);
			return false;
		}
		std::stringstream buffer;
		buffer << importFile.rdbuf();
		const string dump = buffer.str();
		importFile.close();

		const string header = ExportHeader;
		if (dump.compare(0, header.size(), header) != 0)
		{
			logger->Error(Languages::TextUnableToImportDatabase, importFileName, "no RailControl database export");
			return false;
		}

		// Backup of the actual database before it gets overwritten (not needed if the database is empty)
		if (!IsDatabaseEmpty())
		{
			Utils::Utils::CopyFile(logger, filename, filename + ".beforeimport." + to_string(std::time(nullptr)));
		}

		if (!Execute("BEGIN TRANSACTION;"))
		{
			return false;
		}

		bool ret = true;
		for (const char* const table : ExportedTables)
		{
			ret = Execute(string("DELETE FROM ") + table + ";");
			if (!ret)
			{
				break;
			}
		}

		if (ret)
		{
			sqlite3_set_authorizer(db, AuthorizerImport, nullptr);
			char* dbError = nullptr;
			const int rc = sqlite3_exec(db, dump.c_str(), nullptr, nullptr, &dbError);
			sqlite3_set_authorizer(db, nullptr, nullptr);
			if (rc != SQLITE_OK)
			{
				logger->Error(Languages::TextUnableToImportDatabase, importFileName, (dbError == nullptr ? sqlite3_errmsg(db) : dbError));
				ret = false;
			}
			sqlite3_free(dbError);
		}

		if (!ret)
		{
			Execute("ROLLBACK;");
			return false;
		}

		ret = Execute("COMMIT;");
		if (!ret)
		{
			Execute("ROLLBACK;");
			return false;
		}

		logger->Info(Languages::TextDatabaseImported, importFileName);
		return true;
	}
} // namespace Storage

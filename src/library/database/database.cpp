#include "hardware/storage/sdCard.h"
#include <sqlite3.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

const char *callbackData = "Callback function called";
static int dbCallback(void *callbackData, int columnCount, char **columnValues,
                      char **columnNames) {
  int i;
  Serial.printf("%s: ", (const char *)callbackData);
  for (i = 0; i < columnCount; i++) {
    Serial.printf("%s = %s\n", columnNames[i],
                  columnValues[i] ? columnValues[i] : "NULL");
  }
  Serial.printf("\n");
  return 0;
}

int openDb(const char *filename, sqlite3 **db) {
  int resultCode = sqlite3_open(filename, db);
  if (resultCode != SQLITE_OK) {
    Serial.printf("Can't open database: %s\n",
                  *db ? sqlite3_errmsg(*db) : "Unknown error");
    if (*db != nullptr) {
      sqlite3_close(*db);
      *db = nullptr;
    }

    return resultCode;
  }
  Serial.println("Opened database successfully");
  return SQLITE_OK;
}

int db_exec(sqlite3 *db, const char *sql) {
  Serial.println(sql);
  char *errorMessage = nullptr;

  long start = micros();
  int resultCode =
      sqlite3_exec(db, sql, dbCallback, (void *)callbackData, &errorMessage);

  if (resultCode != SQLITE_OK) {
    Serial.printf("SQL error: %s\n",
                  errorMessage ? errorMessage : sqlite3_errmsg(db));

    sqlite3_free(errorMessage);
  } else {
    Serial.println("Operation done successfully");
  }

  Serial.printf("Time taken: %lu\n", micros() - start);
  return resultCode;
}

static int track_playlist_column_exists(sqlite3 *db, bool *exists) {
  sqlite3_stmt *statement = nullptr;
  int resultCode = sqlite3_prepare_v2(db, "PRAGMA table_info(tracks);", -1,
                                      &statement, nullptr);
  if (resultCode != SQLITE_OK) {
    return resultCode;
  }

  *exists = false;
  while ((resultCode = sqlite3_step(statement)) == SQLITE_ROW) {
    const unsigned char *name = sqlite3_column_text(statement, 1);
    if (name != nullptr &&
        strcmp(reinterpret_cast<const char *>(name), "playlistId") == 0) {
      *exists = true;
      break;
    }
  }

  int finalizeResult = sqlite3_finalize(statement);
  if (resultCode != SQLITE_DONE && resultCode != SQLITE_ROW) {
    return resultCode;
  }
  return finalizeResult;
}

void handleDbError(int resultCode, sqlite3 **db) {
  switch (resultCode & 0xFF) {
  case SQLITE_ERROR:
    Serial.println("Database error: SQL statement is invalid.");
    break;
  case SQLITE_INTERNAL:
    Serial.println("Database error: Internal SQLite logic error.");
    break;
  case SQLITE_PERM:
    Serial.println("Database error: Access permission denied.");
    break;
  case SQLITE_ABORT:
    Serial.println("Database error: Operation aborted.");
    break;
  case SQLITE_BUSY:
    Serial.println("Database error: Database is busy.");
    break;
  case SQLITE_LOCKED:
    Serial.println("Database error: Database is locked.");
    break;
  case SQLITE_NOMEM:
    Serial.println("Database error: Not enough memory.");
    break;
  case SQLITE_READONLY:
    Serial.println("Database error: Database is read-only.");
    break;
  case SQLITE_IOERR:
    Serial.println("Database error: Storage I/O error.");
    break;
  case SQLITE_CORRUPT:
    Serial.println("Database error: Database is corrupted.");
    break;
  case SQLITE_FULL:
    Serial.println("Database error: Storage is full.");
    break;
  case SQLITE_CANTOPEN:
    Serial.println("Database error: Cannot open database.");
    break;
  case SQLITE_SCHEMA:
    Serial.println("Database error: Database schema changed.");
    break;
  case SQLITE_TOOBIG:
    Serial.println("Database error: SQL statement or data is too large.");
    break;
  case SQLITE_CONSTRAINT:
    Serial.println("Database error: Constraint violation.");
    break;
  case SQLITE_MISMATCH:
    Serial.println("Database error: Data type mismatch.");
    break;
  case SQLITE_MISUSE:
    Serial.println("Database error: SQLite API used incorrectly.");
    break;
  case SQLITE_NOTADB:
    Serial.println("Database error: File is not a valid SQLite database.");
    break;
  default:
    Serial.printf("Database error: Unknown SQLite error (%d).\n", resultCode);
    break;
  }
  if (db != nullptr && *db != nullptr) {
    int closeResult = sqlite3_close(*db);

    if (closeResult == SQLITE_OK) {
      *db = nullptr;
    } else {
      Serial.printf("Database close failed: %d\n", closeResult);
    }
  }
}

sqlite3 *db = nullptr;
bool initializeDb() {
  if (!SD.begin()) {
    Serial.println("Failed to initialize SD card.");
    return false;
  }

  int resultCode = sqlite3_initialize();
  if (resultCode != SQLITE_OK) {
    Serial.printf("SQLite initialization failed: %d\n", resultCode);
    return false;
  }

  if (openDb("/sd/library.db", &db) != SQLITE_OK) {
    return false;
  }

  resultCode = db_exec(db, "PRAGMA foreign_keys = ON;");
  if (resultCode != SQLITE_OK) {
    handleDbError(resultCode, &db);
    return false;
  }

  // playlists table
  resultCode = db_exec(db, "CREATE TABLE IF NOT EXISTS playlists ("
                           "id INTEGER PRIMARY KEY AUTOINCREMENT,"
                           "title TEXT NOT NULL"
                           ");");
  if (resultCode != SQLITE_OK) {
    handleDbError(resultCode, &db);
    return false;
  }

  // tracks table
  resultCode = db_exec(db, "CREATE TABLE IF NOT EXISTS tracks ("
                           "id INTEGER PRIMARY KEY AUTOINCREMENT,"
                           "title TEXT,"
                           "artist TEXT,"
                           "album TEXT,"
                           "durationMilliseconds INTEGER NOT NULL,"
                           "path TEXT NOT NULL UNIQUE"
                           ");");
  if (resultCode != SQLITE_OK) {
    handleDbError(resultCode, &db);
    return false;
  }

  // playlist + track table
  resultCode = db_exec(db, "CREATE TABLE IF NOT EXISTS playlist_tracks ("
                           "playlistId INTEGER NOT NULL,"
                           "trackId INTEGER NOT NULL,"
                           "position INTEGER NOT NULL,"
                           "PRIMARY KEY (playlistId, trackId),"
                           "FOREIGN KEY (playlistId) REFERENCES playlists(id) "
                           "ON DELETE CASCADE,"
                           "FOREIGN KEY (trackId) REFERENCES tracks(id) "
                           "ON DELETE CASCADE"
                           ");");
  if (resultCode != SQLITE_OK) {
    handleDbError(resultCode, &db);
    return false;
  }

  // artist index
  resultCode = db_exec(db, "CREATE INDEX IF NOT EXISTS idx_tracks_artist "
                           "ON tracks(artist);");
  if (resultCode != SQLITE_OK) {
    handleDbError(resultCode, &db);
    return false;
  }

  // album index
  resultCode = db_exec(db, "CREATE INDEX IF NOT EXISTS idx_tracks_album "
                           "ON tracks(album);");
  if (resultCode != SQLITE_OK) {
    handleDbError(resultCode, &db);
    return false;
  }

  resultCode =
      db_exec(db, "CREATE INDEX IF NOT EXISTS idx_playlist_tracks_trackId "
                  "ON playlist_tracks(trackId);");
  if (resultCode != SQLITE_OK) {
    handleDbError(resultCode, &db);
    return false;
  }

  resultCode = db_exec(db, "CREATE INDEX IF NOT EXISTS idx_tracks_title "
                           "ON tracks(title);");
  if (resultCode != SQLITE_OK) {
    handleDbError(resultCode, &db);
    return false;
  }

  return true;
}

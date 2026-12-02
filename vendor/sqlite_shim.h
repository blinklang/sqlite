/* C side of the Blink bindings in src/sqlite.bl.
 * Every integer crosses as int64_t, the C form of a Blink Int. An index that does not fit a
 * sqlite `int` is out of range, so no binding depends on the width of a sqlite `int`. */
#ifndef SQLITE_SHIM_H
#define SQLITE_SHIM_H

#include <stdint.h>
#include "sqlite3.h"

sqlite3* sqlite_shim_open(const char* path);
int64_t sqlite_shim_close(sqlite3* db);
int64_t sqlite_shim_exec(sqlite3* db, const char* sql);
sqlite3_stmt* sqlite_shim_prepare(sqlite3* db, const char* sql);
int64_t sqlite_shim_errcode(sqlite3* db);
const char* sqlite_shim_errmsg(sqlite3* db);
int64_t sqlite_shim_last_insert_rowid(sqlite3* db);
int64_t sqlite_shim_bind_int(sqlite3_stmt* s, int64_t idx, int64_t val);
int64_t sqlite_shim_bind_double(sqlite3_stmt* s, int64_t idx, double val);
int64_t sqlite_shim_bind_text(sqlite3_stmt* s, int64_t idx, const char* val);
int64_t sqlite_shim_step(sqlite3_stmt* s);
int64_t sqlite_shim_reset(sqlite3_stmt* s);
int64_t sqlite_shim_finalize(sqlite3_stmt* s);
int64_t sqlite_shim_column_count(sqlite3_stmt* s);
int64_t sqlite_shim_column_int(sqlite3_stmt* s, int64_t col);
const char* sqlite_shim_column_text(sqlite3_stmt* s, int64_t col);
const char* sqlite_shim_column_name(sqlite3_stmt* s, int64_t col);

#endif

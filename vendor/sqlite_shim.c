#include <limits.h>
#include <stddef.h>

#include "sqlite_shim.h"

/* NULL on failure, so the Blink side reads None. sqlite3_open hands back a handle even when
 * it fails, and that handle must be closed. */
sqlite3* sqlite_shim_open(const char* path) {
    sqlite3* db = NULL;
    if (sqlite3_open(path, &db) != SQLITE_OK) {
        if (db) sqlite3_close(db);
        return NULL;
    }
    return db;
}

/* close_v2, not close: a statement still open makes the database a zombie that closes when
 * that statement goes, in place of an SQLITE_BUSY that leaves the handle open. */
int64_t sqlite_shim_close(sqlite3* db) {
    return (int64_t)sqlite3_close_v2(db);
}

int64_t sqlite_shim_exec(sqlite3* db, const char* sql) {
    return (int64_t)sqlite3_exec(db, sql, NULL, NULL, NULL);
}

/* NULL both on an error and for SQL with no statement in it; sqlite_shim_errcode tells the
 * two apart, as a prepare that succeeds sets it to SQLITE_OK. */
sqlite3_stmt* sqlite_shim_prepare(sqlite3* db, const char* sql) {
    sqlite3_stmt* stmt = NULL;
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) != SQLITE_OK) {
        return NULL;
    }
    return stmt;
}

int64_t sqlite_shim_errcode(sqlite3* db) {
    return (int64_t)sqlite3_errcode(db);
}

const char* sqlite_shim_errmsg(sqlite3* db) {
    return sqlite3_errmsg(db);
}

int64_t sqlite_shim_last_insert_rowid(sqlite3* db) {
    return (int64_t)sqlite3_last_insert_rowid(db);
}

/* A Blink Int index past the C int range is out of range. A cast would wrap it to a small
 * index and bind or read the wrong column. */
static int shim_index_fits(int64_t idx) {
    return idx >= INT_MIN && idx <= INT_MAX;
}

int64_t sqlite_shim_bind_int(sqlite3_stmt* s, int64_t idx, int64_t val) {
    if (!shim_index_fits(idx)) return SQLITE_RANGE;
    return (int64_t)sqlite3_bind_int64(s, (int)idx, (sqlite3_int64)val);
}

int64_t sqlite_shim_bind_double(sqlite3_stmt* s, int64_t idx, double val) {
    if (!shim_index_fits(idx)) return SQLITE_RANGE;
    return (int64_t)sqlite3_bind_double(s, (int)idx, val);
}

/* SQLITE_TRANSIENT: sqlite copies the text, because the Blink caller frees its C copy when
 * its ffi.scope exits, before the statement runs. */
int64_t sqlite_shim_bind_text(sqlite3_stmt* s, int64_t idx, const char* val) {
    if (!shim_index_fits(idx)) return SQLITE_RANGE;
    return (int64_t)sqlite3_bind_text(s, (int)idx, val, -1, SQLITE_TRANSIENT);
}

int64_t sqlite_shim_step(sqlite3_stmt* s) {
    return (int64_t)sqlite3_step(s);
}

int64_t sqlite_shim_reset(sqlite3_stmt* s) {
    return (int64_t)sqlite3_reset(s);
}

int64_t sqlite_shim_finalize(sqlite3_stmt* s) {
    return (int64_t)sqlite3_finalize(s);
}

int64_t sqlite_shim_column_count(sqlite3_stmt* s) {
    return (int64_t)sqlite3_column_count(s);
}

int64_t sqlite_shim_column_int(sqlite3_stmt* s, int64_t col) {
    if (!shim_index_fits(col)) return 0;
    return (int64_t)sqlite3_column_int64(s, (int)col);
}

/* NULL for an SQL NULL; the Blink side reads it as "". The text lives until the next step,
 * reset or finalize, and the Blink side copies it at once. */
const char* sqlite_shim_column_text(sqlite3_stmt* s, int64_t col) {
    if (!shim_index_fits(col)) return NULL;
    return (const char*)sqlite3_column_text(s, (int)col);
}

const char* sqlite_shim_column_name(sqlite3_stmt* s, int64_t col) {
    if (!shim_index_fits(col)) return NULL;
    return sqlite3_column_name(s, (int)col);
}

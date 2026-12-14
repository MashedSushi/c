#include <sqlite3.h>
#include <stdio.h>
#include <string.h>

static const char SETUP_SQL[] =
    "CREATE TABLE IF NOT EXISTS grades ("
    "name TEXT PRIMARY KEY NOT NULL, "
    "c_grade INTEGER NOT NULL CHECK(c_grade BETWEEN 0 AND 100), "
    "english INTEGER NOT NULL CHECK(english BETWEEN 0 AND 100));"
    "INSERT INTO grades (name, c_grade, english) VALUES "
    "('Minji', 92, 88), ('Jisoo', 78, 94), "
    "('Hyunwoo', 85, 82), ('Soyeon', 96, 91) "
    "ON CONFLICT(name) DO NOTHING;";

static int Search(sqlite3 *db, sqlite3_stmt *query, const char *name)
{
    int rc = sqlite3_bind_text(query, 1, name, -1, SQLITE_TRANSIENT);
    if (rc == SQLITE_OK) rc = sqlite3_step(query);
    if (rc == SQLITE_ROW) {
        printf("%-16s %10s %10s\n", "Name", "C language", "English");
        printf("%-16s %10d %10d\n", name, sqlite3_column_int(query, 0), sqlite3_column_int(query, 1));
    } else if (rc == SQLITE_DONE) {
        puts("No student found.");
    } else {
        fprintf(stderr, "Search failed: %s\n", sqlite3_errmsg(db));
    }
    sqlite3_reset(query);
    sqlite3_clear_bindings(query);
    return rc == SQLITE_ROW || rc == SQLITE_DONE ? SQLITE_OK : rc;
}

int main(void)
{
    sqlite3 *db = NULL;
    if (sqlite3_open("grades.db", &db) != SQLITE_OK) {
        fprintf(stderr, "Cannot open grades.db: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return 1;
    }

    sqlite3_stmt *query = NULL;
    int rc = sqlite3_exec(db, SETUP_SQL, NULL, NULL, NULL);
    if (rc == SQLITE_OK)
        rc = sqlite3_prepare_v2(db, "SELECT c_grade, english FROM grades WHERE name = ?1;", -1, &query, NULL);

    if (rc != SQLITE_OK) {
        fprintf(stderr, "Database setup failed: %s\n", sqlite3_errmsg(db));
    } else {
        char name[128];
        puts("STUDENT GRADE SEARCH");
        puts("Database: grades.db | Subjects: C language, English");
        puts("Sample names: Minji, Jisoo, Hyunwoo, Soyeon");
        puts("Press Enter without a name to exit.");
        for (;;) {
            printf("\nName> ");
            fflush(stdout);
            if (fgets(name, sizeof name, stdin) == NULL) break;
            size_t end = strcspn(name, "\r\n");
            if (name[end] == '\0' && end == sizeof name - 1) {
                int next;
                do { next = getchar(); } while (next != '\n' && next != EOF);
                puts("Name is too long.");
                continue;
            }
            name[end] = '\0';
            if (name[0] == '\0') break;
            rc = Search(db, query, name);
            if (rc != SQLITE_OK) break;
        }
    }

    sqlite3_finalize(query);
    sqlite3_close(db);
    return rc == SQLITE_OK ? 0 : 1;
}

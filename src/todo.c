#include "todo.h"
#include <stdio.h>

void create_todo(const char *description) {
  printf("create: %s\n", description);
}

void list_todos(void) { printf("list\n"); }

void update_todo(int id, const char *description) {
  printf("update: id=%d, description=%s\n", id, description);
}

void done_todo(int id) { printf("done: id=%d\n", id); }

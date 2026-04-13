#include "subcommands.h"
#include "file.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/**
 * @brief 新しいTODOを作成する
 * @param description TODO説明
 */
void create_todo(const char *description) {
  TodoList list = load_todos();

  // キャパシティチェック（容量がいっぱいなら拡張）
  if (list.count >= list.capacity) {
    list.capacity *= 2;
    list.todos = (Todo *)realloc(list.todos, sizeof(Todo) * list.capacity);
  }

  // 次のIDを取得
  int next_id = get_next_id(list);

  // 新しいTODOを追加
  list.todos[list.count].id = next_id;
  strncpy(list.todos[list.count].description, description, 255);
  list.todos[list.count].description[255] = '\0';
  list.todos[list.count].completed = 0;

  list.count++;

  // 保存
  save_todos(list);
  free_todos(list);

  printf("Created TODO (ID: %d)\n", next_id);
}

/**
 * @brief 完了していないTODOを一覧表示する
 */
void list_todos(void) {
  TodoList list = load_todos();

  if (list.count == 0) {
    printf("No TODOs\n");
    free_todos(list);
    return;
  }

  printf("=== Incomplete TODOs ===\n");
  int found = 0;
  for (int i = 0; i < list.count; i++) {
    if (list.todos[i].completed == 0) {
      printf("ID: %d | %s\n", list.todos[i].id, list.todos[i].description);
      found = 1;
    }
  }

  if (!found) {
    printf("No incomplete TODOs\n");
  }

  free_todos(list);
}

/**
 * @brief 指定したIDのTODOの説明を更新する
 * @param id TODO ID
 * @param description 新しい説明
 */
void update_todo(int id, const char *description) {
  TodoList list = load_todos();

  int found = 0;
  for (int i = 0; i < list.count; i++) {
    if (list.todos[i].id == id) {
      strncpy(list.todos[i].description, description, 255);
      list.todos[i].description[255] = '\0';
      found = 1;
      break;
    }
  }

  if (found) {
    save_todos(list);
    printf("Updated TODO (ID: %d)\n", id);
  } else {
    printf("Error: TODO with ID %d not found\n", id);
  }

  free_todos(list);
}

/**
 * @brief 指定したIDのTODOを完了状態に変更する
 * @param id TODO ID
 */
void done_todo(int id) {
  TodoList list = load_todos();

  int found = 0;
  for (int i = 0; i < list.count; i++) {
    if (list.todos[i].id == id) {
      list.todos[i].completed = 1;
      found = 1;
      break;
    }
  }

  if (found) {
    save_todos(list);
    printf("Completed TODO (ID: %d)\n", id);
  } else {
    printf("Error: TODO with ID %d not found\n", id);
  }

  free_todos(list);
}

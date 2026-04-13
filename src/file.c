#include "file.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/**
 * @brief CSV ファイルのパスを取得する
 * @return ホームディレクトリ下の c-todo.csv へのパス（mallocで確保）
 */
static char *get_csv_path(void) {
  const char *home = getenv("HOME");
  if (home == NULL) {
    home = getenv("USERPROFILE");
  }
  if (home == NULL) {
    home = ".";
  }
  size_t len = strlen(home) + strlen("/c-todo.csv") + 1;
  char *path = (char *)malloc(len);
  snprintf(path, len, "%s/c-todo.csv", home);
  return path;
}

/**
 * @brief CSV ファイルから TODOリストを読み込む
 * @return 読み込んだTODOリスト
 */
TodoList load_todos(void) {
  TodoList list;
  list.capacity = 10;
  list.count = 0;
  list.todos = (Todo *)malloc(sizeof(Todo) * list.capacity);

  char *csv_path = get_csv_path();
  FILE *fp = fopen(csv_path, "r");

  if (fp == NULL) {
    free(csv_path);
    return list;
  }

  char line[512];
  while (fgets(line, sizeof(line), fp) != NULL) {
    if (list.count >= list.capacity) {
      list.capacity *= 2;
      list.todos = (Todo *)realloc(list.todos, sizeof(Todo) * list.capacity);
    }

    int id;
    char description[256];
    int completed;

    size_t line_len = strlen(line);
    if (line[line_len - 1] == '\n') {
      line[line_len - 1] = '\0';
    }

    char *comma1 = strchr(line, ',');
    char *comma2 = strchr(comma1 + 1, ',');

    id = atoi(line);
    strncpy(description, comma1 + 1, comma2 - comma1 - 1);
    description[comma2 - comma1 - 1] = '\0';
    completed = atoi(comma2 + 1);

    list.todos[list.count].id = id;
    strncpy(list.todos[list.count].description, description, 255);
    list.todos[list.count].description[255] = '\0';
    list.todos[list.count].completed = completed;
    list.count++;
  }

  fclose(fp);
  free(csv_path);

  return list;
}

/**
 * @brief TODOリストを CSV ファイルに保存する
 * @param list 保存するTODOリスト
 */
void save_todos(TodoList list) {
  char *csv_path = get_csv_path();
  FILE *fp = fopen(csv_path, "w");

  if (fp == NULL) {
    free(csv_path);
    return;
  }

  for (int i = 0; i < list.count; i++) {
    fprintf(fp, "%d,%s,%d\n", list.todos[i].id, list.todos[i].description,
            list.todos[i].completed);
  }

  fclose(fp);
  free(csv_path);
}

/**
 * @brief 次のTODO IDを取得する
 * @param list TODOリスト
 * @return 次に使用するID
 */
int get_next_id(TodoList list) {
  int max_id = 0;
  for (int i = 0; i < list.count; i++) {
    if (list.todos[i].id > max_id) {
      max_id = list.todos[i].id;
    }
  }
  return max_id + 1;
}

/**
 * @brief TODOリストのメモリを解放する
 * @param list 解放するTODOリスト
 */
void free_todos(TodoList list) {
  if (list.todos != NULL) {
    free(list.todos);
  }
}

#include "file.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/**
 * @brief モック用の初期データを作成する
 * @return 5個のTODOを含むリスト
 */
TodoList load_todos(void) {
  TodoList list;
  list.capacity = 10;
  list.count = 5;
  list.todos = (Todo *)malloc(sizeof(Todo) * list.capacity);

  // モック用の初期データ（completed が 0 と 1 を混在）
  list.todos[0] = (Todo){1, "買い物", 0};
  list.todos[1] = (Todo){2, "レポート提出", 1};
  list.todos[2] = (Todo){3, "メール返信", 0};
  list.todos[3] = (Todo){4, "会議準備", 1};
  list.todos[4] = (Todo){5, "コード確認", 0};

  printf("[DEBUG] load_todos: %d個のTODOを読み込みました\n", list.count);
  return list;
}

/**
 * @brief TODOリストを保存する（モック：デバッグ出力のみ）
 * @param list 保存するTODOリスト
 */
void save_todos(TodoList list) {
  printf("[DEBUG] save_todos: %d個のTODOを保存しました\n", list.count);
  for (int i = 0; i < list.count; i++) {
    printf("[DEBUG]   id=%d, description='%s', completed=%d\n",
           list.todos[i].id, list.todos[i].description,
           list.todos[i].completed);
  }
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
    printf("[DEBUG] free_todos: メモリを解放しました\n");
  }
}

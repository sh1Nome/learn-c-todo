#ifndef FILE_H
#define FILE_H

#include "todo.h"

/**
 * @brief TODOのリスト（動的配列を管理）
 */
typedef struct {
  Todo *todos;  // ポインタ（動的配列）
  int count;    // 現在のTODO数
  int capacity; // 確保済みメモリの容量
} TodoList;

/**
 * @brief TODOリストを読み込む
 * @return 読み込んだTODOリスト
 */
TodoList load_todos(void);

/**
 * @brief TODOリストを保存する
 * @param list 保存するTODOリスト
 */
void save_todos(TodoList list);

/**
 * @brief 次のTODO IDを取得する
 * @param list TODOリスト
 * @return 次に使用するID
 */
int get_next_id(TodoList list);

/**
 * @brief TODOリストのメモリを解放する
 * @param list 解放するTODOリスト
 */
void free_todos(TodoList list);

#endif

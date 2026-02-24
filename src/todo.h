#ifndef TODO_H
#define TODO_H

/**
 * @brief TODO項目を表す構造体
 */
typedef struct {
  int id;                // ID
  char description[256]; // 説明
  int completed;         // 完了フラグ（0: 未完了、1: 完了）
} Todo;

/**
 * @brief TODOのリスト（動的配列を管理）
 */
typedef struct {
  Todo *todos;  // ポインタ（動的配列）
  int count;    // 現在のTODO数
  int capacity; // 確保済みメモリの容量
} TodoList;

#endif

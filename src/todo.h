#ifndef TODO_H
#define TODO_H

typedef struct {
  int id;
  char description[256];
  int completed;
} Todo;

/**
 * @brief 新しいTODOを作成する
 * @param description TODO説明
 */
void create_todo(const char *description);

/**
 * @brief 完了していないTODOを一覧表示する
 */
void list_todos(void);

/**
 * @brief 指定したIDのTODOの説明を更新する
 * @param id TODO ID
 * @param description 新しい説明
 */
void update_todo(int id, const char *description);

/**
 * @brief 指定したIDのTODOを完了状態に変更する
 * @param id TODO ID
 */
void done_todo(int id);

#endif

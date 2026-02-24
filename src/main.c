#include "subcommands.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/**
 * @brief 使用方法を標準エラー出力に表示する
 * @param program_name プログラム名
 */
void print_usage(const char *program_name) {
  fprintf(stderr, "Usage:\n");
  fprintf(stderr, "  %s create <description>\n", program_name);
  fprintf(stderr, "  %s ls|list\n", program_name);
  fprintf(stderr, "  %s update <id> <description>\n", program_name);
  fprintf(stderr, "  %s done <id>\n", program_name);
}

/**
 * @brief メインエントリーポイント
 *
 * コマンド行引数をパースして、対応するアプリケーション層の関数を呼び出す。
 *
 * @param argc 引数の個数
 * @param argv 引数の配列
 * @return 成功時は0、エラー時は1
 */
int main(int argc, char *argv[]) {
  if (argc < 2) {
    print_usage(argv[0]);
    return 1;
  }

  const char *command = argv[1];

  if (strcmp(command, "create") == 0) {
    if (argc < 3) {
      fprintf(stderr, "Error: description is required\n");
      return 1;
    }
    create_todo(argv[2]);
  } else if (strcmp(command, "ls") == 0 || strcmp(command, "list") == 0) {
    list_todos();
  } else if (strcmp(command, "update") == 0) {
    if (argc < 4) {
      fprintf(stderr, "Error: id and description are required\n");
      return 1;
    }
    int id = atoi(argv[2]);
    update_todo(id, argv[3]);
  } else if (strcmp(command, "done") == 0) {
    if (argc < 3) {
      fprintf(stderr, "Error: id is required\n");
      return 1;
    }
    int id = atoi(argv[2]);
    done_todo(id);
  } else {
    fprintf(stderr, "Error: unknown command '%s'\n", command);
    print_usage(argv[0]);
    return 1;
  }

  return 0;
}

# TODO プロジェクト - 今後の作業メモ

## 現在の状態

ファイル構成:

```
src/
  ├── main.c              (CLIパーサー)
  ├── subcommands.h       (ビジネスロジック宣言)
  ├── subcommands.c       (ビジネスロジック実装)
  ├── file.h              (I/O関数宣言)
  ├── file.c              (I/O関数実装・モック)
  ├── todo.h              (構造体定義)
  └── todo.c              (構造体定義 + ビジネスロジック置き場)
```

責務分離:
- todo.h / todo.c: 構造体定義 + ビジネスロジック
- file.h / file.c: ファイルI/O処理
- subcommands.h / subcommands.c: コマンド処理ロジック
- main.c: CLIコマンド解析

## 今後の作業

1. ロジックの分割・整理 (todo.c へ移行)

subcommands.c から以下の処理を todo.c に移す（責務分離）:
- create_todo() のデータ生成部分
- list_todos() のフィルタリング部分
- update_todo() の検索・検証ロジック
- done_todo() の検索・検証ロジック

subcommands.c は todo.c の関数を呼び出してUIに返すだけになる

2. file.c の本実装 (モック → 実装)

現在: モック実装（メモリ上の固定データ、printデバッグ出力）

やること:
- load_todos(): ~/.c-todo.csv から読み込む
- save_todos(): ~/.c-todo.csv に書き込む
- get_next_id(): ファイルから読み込んだデータで最大IDを計算

注意:
- ホームディレクトリの取得
- ファイルが存在しない場合のハンドリング
- メモリ管理と error handling


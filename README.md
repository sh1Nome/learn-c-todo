# learn-c-todo

C言語の学習用プロジェクト。ファイルベースのTODOリスト管理ツール。

## 仕様

### コマンド

- `c-todo create <description>` - TODOを作成（ID自動採番）
- `c-todo ls` or `c-todo list` - 未完了のTODOを表示
- `c-todo update <id> <description>` - TODOの説明を更新
- `c-todo done <id>` - TODOを完了状態に変更

### データ形式

`~/c-todo.csv` に保存：

```csv
id,description,completed
1,買い物,0
2,レポート,1
```

## インストール

```bash
make
```

`make clean` でクリーン。

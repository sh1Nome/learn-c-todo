# コンパイラと基本設定
CC = gcc
CFLAGS = -Wall -Wextra -std=c99

# ディレクトリ設定
SRCDIR = src
OBJDIR = obj
TARGET = c-todo

# ソースファイルとオブジェクトファイル
# SOURCES: コンパイル対象のソースファイル一覧
SOURCES = $(SRCDIR)/main.c $(SRCDIR)/todo.c $(SRCDIR)/file.c $(SRCDIR)/subcommands.c
# OBJECTS: 置換規則で SOURCES を変換（src/xxx.c → obj/xxx.o）
# 形式: $(変数:置換パターン=置換先)
# $(SRCDIR)/%.c : マッチパターン（src/で始まり.cで終わる）
# $(OBJDIR)/%.o : 置換先パターン（obj/で始まり.oで終わる）
OBJECTS = $(SOURCES:$(SRCDIR)/%.c=$(OBJDIR)/%.o)

# デフォルトターゲット: 実行ファイルをビルド
all: $(TARGET)

# 実行ファイルをビルド（オブジェクトファイルをリンク）
# 自動変数:
#   $@ : ターゲット名（c-todo）
#   $^ : すべての依存ファイル（obj/main.o obj/todo.o）
$(TARGET): $(OBJECTS)
	$(CC) $(CFLAGS) -o $@ $^

# ソースファイルをコンパイルしてオブジェクトファイルを生成
# %.o はパターンルール（任意の.oファイルにマッチ）
# 自動変数:
#   $@ : ターゲット名（obj/%.o）
#   $< : 最初の依存ファイル（src/%.c）
# @mkdir : @ は コマンドをエコーしない（表示しない）
$(OBJDIR)/%.o: $(SRCDIR)/%.c
	@mkdir -p $(OBJDIR)
	$(CC) $(CFLAGS) -c -o $@ $<

# ビルド産物と TODO の CSV をクリーン
clean:
	rm -rf $(OBJDIR) $(TARGET) ~/c-todo.csv

# .PHONY: makeに「このターゲットはファイルではなくコマンド」と伝える
.PHONY: all clean

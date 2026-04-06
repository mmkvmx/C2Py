CC     = gcc
BISON  = bison
FLEX   = flex

all: c2py.exe

c2py.exe: parser.tab.c lex.yy.c
	$(CC) -o c2py.exe parser.tab.c lex.yy.c

parser.tab.c parser.tab.h: parser.y
	$(BISON) -d parser.y

lex.yy.c: lexer.l parser.tab.h
	$(FLEX) lexer.l

# Запуск
run: c2py.exe
	./c2py.exe < input.c > output.py
	@echo "=== output.py ==="
	@cat output.py

# Тест
test: c2py.exe
	./c2py.exe < test.c > out_test.py
	@echo "=== out_test.py ==="
	@cat out_test.py

# Чистка — работает в MSYS и MinGW
clean:
	rm -f c2py.exe parser.tab.c parser.tab.h lex.yy.c output.py out_test.py
	@echo "Clean completed."

.PHONY: all clean run test
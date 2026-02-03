CFLAGS = -O3 -Wall -Werror -g -MMD
LDFLAGS = -rdynamic -g

LDFLAGS += -lraylib -lm

HEADERS = $(wildcard *.h)
SRCS = $(wildcard *.c)
OBJS = $(SRCS:.c=.o)
EXE = hello-raylib

$(EXE): $(OBJS)
	$(CC) $^ -o $@ $(LDFLAGS)

-include *.d

run: $(EXE)
	./$(EXE)

format:
	clang-format -i $(HEADERS) $(SRCS)

clean:
	rm -rf *.d $(OBJS) $(EXE) web

web:
	emcmake cmake -B web -DPLATFORM=Web
	emmake make -C web -j$(nproc)
	ln -sf hello-raylib.html web/index.html

serve: web
	uvx python -m http.server -d web

.PHONY: run format clean web

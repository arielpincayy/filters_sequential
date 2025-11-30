CC = gcc
CFLAGS = -Wall -O2 -I.
LDFLAGS = -lm

# 1. Definimos las fuentes de la lógica (lo que va en el .so)
LIB_SRC = src/utils/image.c src/filters/filters.c

# 2. Definimos la fuente del ejecutable (donde está el main)
MAIN_SRC = src/main.c

# 3. Nombres de salida
OUT = ./output/main
LIB_OUT = ./output/libfiltersseq.so

# Objetivo por defecto: crea ambos
all: folders $(OUT) $(LIB_OUT)

# Regla para crear el ejecutable normal
$(OUT): $(MAIN_SRC) $(LIB_SRC)
	$(CC) $(CFLAGS) $(MAIN_SRC) $(LIB_SRC) -o $(OUT) $(LDFLAGS)

# Regla para crear la librería compartida (.so)
# Nota: Se usa -shared y -fPIC. Se excluye main.c
$(LIB_OUT): $(LIB_SRC)
	$(CC) $(CFLAGS) -fPIC -shared $(LIB_SRC) -o $(LIB_OUT) $(LDFLAGS)

# Utilidad para crear la carpeta output si no existe
folders:
	@mkdir -p ./output

clean:
	rm -f $(OUT) $(LIB_OUT)

.PHONY: all clean folders
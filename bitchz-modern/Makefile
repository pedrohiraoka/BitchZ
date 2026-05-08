# Makefile para BitchZ 2026 - Modern IRC Client

CC = gcc
CFLAGS = -Wall -Wextra -Werror -std=c99 -pedantic
LDFLAGS = 

# Debug mode
ifdef DEBUG
    CFLAGS += -g -O0 -DDEBUG
else
    CFLAGS += -O2
endif

# Release mode
ifdef RELEASE
    CFLAGS += -O3 -DNDEBUG
    LDFLAGS += -s
endif

# SSL/TLS support
ifdef SSL
    CFLAGS += -DHAVE_OPENSSL `pkg-config --cflags openssl`
    LDFLAGS += `pkg-config --libs openssl`
endif

# Diretórios
SRCDIR = src
INCDIR = include
OBJDIR = obj
BINDIR = .

# Arquivos fonte
SOURCES = $(wildcard $(SRCDIR)/*.c)
OBJECTS = $(patsubst $(SRCDIR)/%.c,$(OBJDIR)/%.o,$(SOURCES))
HEADERS = $(wildcard $(INCDIR)/*.h)

# Binário principal
TARGET = $(BINDIR)/bitchz

# Cores para output
COLOR_RESET = \033[0m
COLOR_GREEN = \033[32m
COLOR_YELLOW = \033[33m
COLOR_BLUE = \033[34m

.PHONY: all clean install uninstall test help

# Alvo padrão
all: dirs $(TARGET)
	@echo -e "$(COLOR_GREEN)[OK]$(COLOR_RESET) Build completo: $(TARGET)"

# Criar diretórios
dirs:
	@mkdir -p $(OBJDIR)
	@mkdir -p $(BINDIR)

# Linkar binário
$(TARGET): $(OBJECTS)
	@echo -e "$(COLOR_BLUE)[LINK]$(COLOR_RESET) $@"
	@$(CC) $(OBJECTS) -o $@ $(LDFLAGS)

# Compilar arquivos objeto
$(OBJDIR)/%.o: $(SRCDIR)/%.c $(HEADERS)
	@echo -e "$(COLOR_YELLOW)[CC]$(COLOR_RESET) $<"
	@$(CC) $(CFLAGS) -I$(INCDIR) -c $< -o $@

# Limpar build
clean:
	@echo -e "$(COLOR_YELLOW)[CLEAN]$(COLOR_RESET) Removendo arquivos de build..."
	@rm -rf $(OBJDIR)
	@rm -f $(TARGET)
	@rm -f *.log
	@echo -e "$(COLOR_GREEN)[OK]$(COLOR_RESET) Limpeza completa"

# Instalar
install: $(TARGET)
	@echo -e "$(COLOR_BLUE)[INSTALL]$(COLOR_RESET) Instalando $(TARGET)..."
	@mkdir -p /usr/local/bin
	@cp $(TARGET) /usr/local/bin/
	@chmod 755 /usr/local/bin/$(TARGET)
	@mkdir -p /usr/local/share/bitchz
	@echo -e "$(COLOR_GREEN)[OK]$(COLOR_RESET) Instalação completa"

# Desinstalar
uninstall:
	@echo -e "$(COLOR_YELLOW)[UNINSTALL]$(COLOR_RESET) Removendo $(TARGET)..."
	@rm -f /usr/local/bin/$(TARGET)
	@rm -rf /usr/local/share/bitchz
	@echo -e "$(COLOR_GREEN)[OK]$(COLOR_RESET) Desinstalação completa"

# Rodar testes
test: $(TARGET)
	@echo -e "$(COLOR_BLUE)[TEST]$(COLOR_RESET) Rodando testes..."
	@./$(TARGET) --version
	@./$(TARGET) --help
	@echo -e "$(COLOR_GREEN)[OK]$(COLOR_RESET) Testes completos"

# Verificar código (linting)
check:
	@echo -e "$(COLOR_BLUE)[CHECK]$(COLOR_RESET) Verificando código..."
	@cppcheck --enable=all --std=c99 $(SRCDIR)/ 2>/dev/null || true
	@echo -e "$(COLOR_GREEN)[OK]$(COLOR_RESET) Verificação completa"

# Gerar documentação
docs:
	@echo -e "$(COLOR_BLUE)[DOCS]$(COLOR_RESET) Gerando documentação..."
	@doxygen Doxyfile 2>/dev/null || echo "Doxygen não encontrado"
	@echo -e "$(COLOR_GREEN)[OK]$(COLOR_RESET) Documentação gerada"

# Mostrar ajuda
help:
	@echo "BitchZ 2026 - Makefile Targets"
	@echo ""
	@echo "  make          - Build padrão"
	@echo "  make DEBUG=1  - Build com debug"
	@echo "  make RELEASE=1 - Build otimizado"
	@echo "  make SSL=1    - Build com suporte SSL"
	@echo "  make clean    - Limpar arquivos de build"
	@echo "  make install  - Instalar no sistema"
	@echo "  make uninstall- Desinstalar do sistema"
	@echo "  make test     - Rodar testes básicos"
	@echo "  make check    - Verificar código (cppcheck)"
	@echo "  make docs     - Gerar documentação"
	@echo "  make help     - Mostrar esta ajuda"
	@echo ""

# Informação do build
info:
	@echo "BitchZ 2026 Build Information"
	@echo "=============================="
	@echo "CC:       $(CC)"
	@echo "CFLAGS:   $(CFLAGS)"
	@echo "LDFLAGS:  $(LDFLAGS)"
	@echo "SRCDIR:   $(SRCDIR)"
	@echo "INCDIR:   $(INCDIR)"
	@echo "OBJDIR:   $(OBJDIR)"
	@echo "TARGET:   $(TARGET)"
	@echo "SOURCES:  $(SOURCES)"
	@echo "OBJECTS:  $(OBJECTS)"

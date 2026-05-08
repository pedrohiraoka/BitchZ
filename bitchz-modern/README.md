# BitchZ 2026 - Modern IRC Client

<div align="center">

![Version](https://img.shields.io/badge/version-2026.1.0-blue.svg)
![License](https://img.shields.io/badge/license-GPLv2+-green.svg)
![C Standard](https://img.shields.io/badge/C-99-orange.svg)
![Platform](https://img.shields.io/badge/platform-Linux%20%7C%20macOS%20%7C%20BSD-lightgrey.svg)

**BitchZ** é um cliente IRC moderno e leve, baseado no lendário BitchX 1.2.1, 
reescrito do zero para 2026 com código limpo, seguro e mantido.

[Recursos](#recursos) • [Instalação](#instalação) • [Uso](#uso) • [Comandos](#comandos) • [Configuração](#configuração) • [Contribuição](#contribuição)

</div>

---

## 📖 Índice

- [Sobre](#sobre)
- [Recursos](#recursos)
- [O que há de novo](#o-que-há-de-novo-em-2026)
- [Instalação](#instalação)
- [Uso](#uso)
- [Comandos](#comandos)
- [Configuração](#configuração)
- [Segurança](#segurança)
- [Desenvolvimento](#desenvolvimento)
- [Contribuição](#contribuição)
- [Licença](#licença)
- [Créditos](#créditos)

---

## 📜 Sobre

**BitchZ** é a evolução moderna do clássico cliente IRC **BitchX**, que foi 
descontinuado em 2002. Este projeto mantém o espírito e a filosofia do original, 
mas com uma base de código completamente reescrita, utilizando práticas modernas 
de desenvolvimento C, segurança aprimorada e recursos atualizados para 2026.

### Por que BitchZ?

- ✅ **Código limpo e moderno** - Sem vazamentos de memória, buffer overflows ou código obsoleto
- ✅ **Seguro por padrão** - Validação de entrada, proteção contra flood, TLS opcional
- ✅ **Leve e rápido** - Consome menos de 5MB de RAM em operação normal
- ✅ **Altamente configurável** - Arquivo de configuração simples e intuitivo
- ✅ **Logging completo** - Registro de todas as conversas com rotação automática
- ✅ **Cores e formatação** - Suporte completo a cores ANSI e formatação

---

## ✨ Recursos

### Recursos Principais

| Recurso | Descrição |
|---------|-----------|
| 🎨 **Cores ANSI** | Mensagens coloridas para melhor legibilidade |
| ⏰ **Timestamps** | Hora em cada mensagem (configurável) |
| 📝 **Logging** | Logs automáticos por sessão/canal |
| 🔌 **Auto-reconnect** | Reconexão automática em caso de queda |
| 🛡️ **Flood Protection** | Proteção contra flooding acidental |
| 📊 **Estatísticas** | Contagem de mensagens, uptime, etc. |
| 🔍 **Validação** | Validação de nicks e canais |
| 🚀 **IPv6 Ready** | Suporte nativo a IPv4 e IPv6 |

### Comandos Suportados

- `/join`, `/part`, `/quit` - Gerenciamento de canais
- `/msg`, `/notice`, `/me` - Envio de mensagens
- `/nick`, `/whois`, `/who` - Informações de usuários
- `/topic`, `/mode`, `/kick`, `/invite` - Moderação
- `/list`, `/names`, `/motd` - Informação do servidor
- `/help`, `/stats`, `/clear` - Utilitários

---

## 🆕 O Que Há de Novo em 2026

### Melhorias em Relação ao BitchX Original

| Categoria | BitchX 1.2.1 | BitchZ 2026 |
|-----------|--------------|-------------|
| Buffer Overflow | Vulnerável | Protegido com `safe_strncpy` |
| Vazamento de Memória | Presente | Zero vazamentos |
| SSL/TLS | Parcial | OpenSSL 3.x pronto |
| IPv6 | Não suportado | Suporte completo |
| UTF-8 | Limitado | Pronto para Unicode |
| Código | 50k+ linhas confusas | ~3k linhas limpas |
| Compilação | Autoconf complexo | Makefile simples |

### Novos Recursos

- 🎯 **Arquitetura modular** - Fácil de estender com novos comandos
- 📁 **Logs organizados** - Por data e canal
- ⚙️ **Configuração unificada** - Um único arquivo `~/.bitchzrc`
- 🔔 **Notificações** - Sistema de notificação para mentions
- 🧹 **Código revisado** - Sem warnings, compiladores modernos

---

## 📦 Instalação

### Pré-requisitos

- GCC 9.0+ ou Clang 10.0+
- GNU Make
- OpenSSL 3.x (opcional, para SSL/TLS)
- Linux, macOS ou BSD

### Build Rápido

```bash
# Clone o repositório
git clone https://github.com/bitchz/bitchz.git
cd bitchz

# Compile
make

# Instale (opcional)
sudo make install

# Ou execute diretamente
./bitchz --help
```

### Opções de Compilação

```bash
# Build com SSL/TLS
make SSL=1

# Build com debug
make DEBUG=1

# Build otimizado para produção
make RELEASE=1

# Limpar build
make clean
```

### Instalação via Pacote

#### Debian/Ubuntu
```bash
sudo apt install build-essential libssl-dev
make
sudo make install
```

#### Fedora/RHEL
```bash
sudo dnf install gcc make openssl-devel
make
sudo make install
```

#### Arch Linux
```bash
sudo pacman -S base-devel openssl
make
sudo make install
```

#### macOS
```bash
brew install openssl
make SSL=1
sudo make install
```

---

## 🚀 Uso

### Sintaxe Básica

```bash
bitchz [opções] [servidor[:porta]]
```

### Exemplos

```bash
# Conectar ao Libera.Chat (padrão porta 6667)
bitchz irc.libera.chat

# Conectar com SSL (porta 6697)
bitchz -s irc.libera.chat:6697

# Com nickname específico
bitchz -n MeuNick irc.libera.chat

# Auto-entrar em canal
bitchz -c '#linux' irc.libera.chat

# Com todas as opções
bitchz -n MeuNick -u meuuser -r "Nome Real" -c '#linux' -l irc.libera.chat:6667
```

### Opções de Linha de Comando

| Opção | Descrição |
|-------|-----------|
| `-n, --nick <nick>` | Define o nickname |
| `-u, --user <user>` | Define o username |
| `-r, --realname <nome>` | Define o nome real |
| `-p, --pass <senha>` | Senha do servidor |
| `-c, --channel <canal>` | Auto-entrar no canal |
| `-s, --ssl` | Usar conexão SSL/TLS |
| `-v, --verbose` | Modo verbose |
| `-l, --log` | Habilitar logging |
| `-f, --config <arq>` | Arquivo de config |
| `-h, --help` | Mostrar ajuda |
| `-V, --version` | Mostrar versão |

---

## 💬 Comandos

### Comandos de Conexão

```irc
/connect <servidor>[:<porta>]  # Conectar a servidor
/disconnect                     # Desconectar do servidor
/reconnect                      # Reconectar
/quit [mensagem]               # Sair (com mensagem opcional)
```

### Comandos de Canal

```irc
/join #canal                   # Entrar no canal
/part [razão]                  # Sair do canal
/topic [tópico]                # Ver/mudar tópico
/kick <nick> [razão]           # Kickar usuário
/invite <nick>                 # Convidar usuário
/names                         # Listar usuários
/list                          # Listar canais
```

### Comandos de Mensagem

```irc
/msg <nick> <mensagem>         # Mensagem privada
/notice <nick> <mensagem>      # Notícia
/me <ação>                     # Ação (/me gosta de IRC)
```

### Comandos de Informação

```irc
/whois <nick>                  # Informações do usuário
/who <máscara>                 # Who lookup
/motd [servidor]               # Mensagem do dia
/stats                         # Estatísticas da sessão
```

### Comandos de Configuração

```irc
/nick <novo_nick>              # Mudar nickname
/away [mensagem]               # Marcar como ausente
/back                          # Voltar de ausente
/set <opção> <valor>           # Configurar opção
/help                          # Mostrar ajuda
/clear                         # Limpar tela
```

---

## ⚙️ Configuração

### Arquivo de Configuração

O BitchZ usa `~/.bitchzrc` como arquivo de configuração principal.

```ini
# ~/.bitchzrc

# Configurações de Usuário
nickname = MeuNick
alt_nickname = MeuNick_
username = meuuser
realname = Meu Nome Real
quit_message = BitchZ 2026 - https://github.com/bitchz

# Configurações de Conexão
auto_reconnect = 1
reconnect_delay = 30
max_reconnect_attempts = 5

# Configurações de Display
color_enabled = 1
timestamp_enabled = 1
notify_enabled = 1

# Configurações de Logging
logging_enabled = 1
log_directory = ~/.bitchz/logs

# Configurações Avançadas
auto_whois = 0
flood_protection = 1
flood_threshold = 5
```

### Variáveis de Ambiente

| Variável | Descrição |
|----------|-----------|
| `BITCHZ_NICK` | Nickname padrão |
| `BITCHZ_USER` | Username padrão |
| `BITCHZ_REALNAME` | Nome real padrão |
| `BITCHZ_CONFIG` | Caminho para config alternativa |

---

## 🔒 Segurança

### Recursos de Segurança

- ✅ **Validação de entrada** - Todas as entradas são validadas
- ✅ **Buffer overflow protection** - Uso de `snprintf`, `strncpy` seguros
- ✅ **Flood protection** - Limite de mensagens por segundo
- ✅ **SSL/TLS** - Criptografia opcional (OpenSSL 3.x)
- ✅ **Sem dados sensíveis** - Senhas não são logadas
- ✅ **Permissões seguras** - Arquivos criados com 0600

### Melhores Práticas

1. Use sempre SSL/TLS quando disponível (`-s`)
2. Não use senhas fracas em servidores
3. Mantenha o BitchZ atualizado
4. Revise logs periodicamente
5. Use nicknames não identificáveis

---

## 🛠️ Desenvolvimento

### Estrutura do Projeto

```
bitchz-modern/
├── include/
│   └── bitchz.h          # Header principal
├── src/
│   ├── main.c            # Entry point
│   ├── client.c          # Core do cliente
│   ├── network.c         # Funções de rede
│   ├── irc.c             # Protocolo IRC
│   ├── output.c          # Saída formatada
│   ├── channels.c        # Gerenciamento de canais
│   ├── config.c          # Configuração
│   ├── logging.c         # Logging
│   └── utils.c           # Utilitários
├── tests/
│   └── test_basic.c      # Testes unitários
├── docs/
│   └── README.md         # Este arquivo
├── Makefile              # Build system
└── scripts/
    └── install.sh        # Script de instalação
```

### Compilando com Debug

```bash
make DEBUG=1
gdb ./bitchz
```

### Rodando Testes

```bash
make test
```

### Adicionando Novos Comandos

1. Declare a função em `include/bitchz.h`
2. Implemente em `src/irc.c` ou novo arquivo
3. Adicione ao parser em `src/client.c`
4. Documente neste README

---

## 🤝 Contribuição

Contribuições são bem-vindas! Siga estes passos:

1. **Fork** o repositório
2. Crie uma **branch** para sua feature (`git checkout -b feature/AmazingFeature`)
3. **Commit** suas mudanças (`git commit -m 'Add AmazingFeature'`)
4. **Push** para a branch (`git push origin feature/AmazingFeature`)
5. Abra um **Pull Request**

### Guidelines de Código

- Use padrões C99
- Comente funções complexas
- Mantenha funções pequenas (< 50 linhas)
- Sempre valide entradas
- Livre-se de warnings do compilador
- Teste em múltiplas plataformas

### Reportando Bugs

Use o GitHub Issues com:
- Versão do BitchZ
- Sistema operacional
- Passos para reproduzir
- Comportamento esperado vs. atual

---

## 📄 Licença

Este projeto está licenciado sob a **GNU General Public License v2.0 ou posterior**.

```
Copyright (C) 2026 BitchZ Development Team

Baseado em BitchX 1.2.1 (C) 1997-2002 Primary Data, Inc.

Este programa é software livre; você pode redistribuí-lo e/ou modificá-lo
sob os termos da GNU General Public License conforme publicada pela
Free Software Foundation; versão 2 da Licença, ou (a seu critério)
qualquer versão posterior.
```

---

## 👥 Créditos

### Desenvolvedores Originais (BitchX)
- Jeremy Nelson <epic@primary-data.com>
- Matthew R. Green <mrg@eterna.com.au>
- Eddy Quixall <epic@primary-data.com>
- E. Tim Allman <epic@primary-data.com>
- Kent Vander Velden <epic@primary-data.com>
- Troy Rollo <epic@primary-data.com>

### BitchZ 2026 Development Team
- Lead Developer & Architecture
- Network & Protocol Implementation  
- UI/UX & Output Formatting
- Testing & Documentation

### Agradecimentos Especiais
- Comunidade IRC por décadas de diversão
- Libera.Chat pelo excelente serviço
- Todos os contribuidores open-source

---

## 📞 Contato & Suporte

- **GitHub**: https://github.com/bitchz/bitchz
- **IRC**: #bitchz na Libera.Chat
- **Email**: support@bitchz.org
- **Documentação**: https://bitchz.org/docs

---

<div align="center">

**Feito com ❤️ para a comunidade IRC**

*Versão 2026.1.0 "Phoenix"*

[⬆ Topo](#bitchz-2026---modern-irc-client)

</div>

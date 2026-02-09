# Ryuu

A modular C++20 Discord bot built with [DPP](https://dpp.dev/) (D++ library). 38 slash commands across 4 categories — utility, moderation, fun, and developer tools.

Built for the **Sentra Labs** dev community server.

## Features

### Utility (8 commands)
| Command | Description |
|---------|-------------|
| `/ping` | Check bot latency |
| `/hello` | Greet the bot |
| `/serverinfo` | Display server details |
| `/userinfo` | Display user details |
| `/avatar` | Show a user's avatar |
| `/roleinfo` | Display role details |
| `/uptime` | Show bot uptime |
| `/help` | List all commands |

### Moderation (10 commands)
| Command | Description |
|---------|-------------|
| `/kick` | Kick a member |
| `/ban` | Ban a member |
| `/unban` | Unban a user by ID |
| `/mute` | Timeout a member |
| `/unmute` | Remove timeout |
| `/clear` | Bulk delete messages (1-100) |
| `/slowmode` | Set channel slowmode |
| `/lock` | Lock a channel |
| `/unlock` | Unlock a channel |
| `/warn` | Warn a user with embed log |

### Fun (11 commands)
| Command | Description |
|---------|-------------|
| `/roll` | Roll a dice (configurable sides) |
| `/eightball` | Ask the magic 8-ball |
| `/coinflip` | Flip a coin |
| `/choose` | Random pick from options |
| `/quote` | Random inspirational quote |
| `/poll` | Create Yes/No or multi-choice polls |
| `/rps` | Rock-paper-scissors |
| `/math` | Evaluate math expressions |
| `/remind` | Set a timed reminder |
| `/embed` | Create custom embeds |
| `/trivia` | Programming quiz with buttons |

### Dev Tools (9 commands)
| Command | Description |
|---------|-------------|
| `/code` | Syntax-highlighted code blocks |
| `/base64` | Base64 encode/decode |
| `/hash` | SHA-256 hash (pure C++) |
| `/timestamp` | Unix timestamp converter |
| `/color` | Color preview with RGB + HSL |
| `/urlencode` | URL encode/decode |
| `/json` | JSON prettifier |
| `/timer` | Pomodoro focus timer |
| `/snippet` | Per-guild code snippet manager |

## Project Structure

```
src/
├── main.cpp                 # Bot init, event routing (~85 lines)
├── globals.h                # Shared state (uptime, snippets)
├── helpers.h                # Utility functions (RNG, token loader, formatters)
├── utils/
│   ├── math_eval.h          # Recursive descent math parser
│   ├── base64.h             # Base64 codec
│   ├── url_codec.h          # URL encode/decode
│   ├── sha256.h             # Pure C++ SHA-256
│   ├── json_fmt.h           # JSON formatter
│   └── trivia.h             # Trivia question bank
├── commands/
│   ├── register.h           # Slash command definitions
│   ├── utility.h            # Utility command handlers
│   ├── moderation.h         # Moderation command handlers
│   ├── fun.h                # Fun command handlers
│   └── devtools.h           # Dev tools command handlers
└── handlers/
    └── button_click.h       # Button interaction handler (trivia)
```

Header-only architecture — `main.cpp` is the single compilation unit. No complex build dependencies.

## Requirements

- C++20 compiler (GCC 11+, Clang 14+)
- [DPP](https://dpp.dev/) library installed
- CMake 3.22+

## Build

```bash
# Clone
git clone https://github.com/zhugez/ryuu.git
cd ryuu

# Configure and build
cmake -B build
cmake --build build

# Set your bot token
echo "DISCORD_BOT_TOKEN=your_token_here" > .env

# Run
./build/ryuu
```

## Configuration

The bot reads `DISCORD_BOT_TOKEN` from:
1. Environment variable (checked first)
2. `.env` file in the working directory

Commands are registered per-guild for instant updates (no ~1hr global command delay).

## Tech Details

- **No external dependencies** beyond DPP — SHA-256, Base64, URL codec, math evaluator, and JSON formatter are all pure C++ implementations
- **No database** — snippets are stored in-memory (lost on restart)
- **Thread-safe** snippet storage with `std::mutex`
- **Trivia** uses button interactions with ephemeral responses
- **Polls** use emoji reactions (auto-added by the bot)

## License

MIT

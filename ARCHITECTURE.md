# Guessing Game - A Well-Architected GNOME Application

A simple yet professionally structured word guessing game built with C, GTK4, and libadwaita, demonstrating modern software engineering principles and design patterns.

## 🎯 Game Overview

A straightforward guessing game where:
- The computer selects a random word from a predefined list of 10 words
- User types their guess in real-time, seeing their input displayed above the entry field
- Upon clicking "Guess" or pressing Enter, the game evaluates the guess
- Win message appears for correct guesses, "Try Again" for incorrect ones
- Clean, modern libadwaita UI following GNOME design guidelines

## 🏗️ Architecture & Design Patterns

This project showcases production-quality code organization following SOLID principles:

### 🎨 Design Patterns Used

1. **Repository Pattern** (`word-repository.h/c`, `static-word-repository.h/c`)
   - Abstracts data access for word management
   - Enables easy extension with new word sources (files, databases, APIs)

2. **Dependency Injection** (Throughout)
   - GameEngine receives WordRepository as dependency
   - GameController receives GameEngine as dependency
   - Promotes loose coupling and testability

3. **MVC (Model-View-Controller)** Pattern
   - **Model**: `GameEngine` + `WordRepository` (business logic & data)
   - **View**: `guessinggame-window.ui` + GTK widgets (presentation)
   - **Controller**: `GameController` (coordination between Model & View)

4. **Strategy Pattern** (`game-controller.c`)
   - UI update functions passed as function pointers
   - Allows different UI implementations without changing controller logic

5. **Observer Pattern** (GObject signals)
   - GameEngine emits signals for state changes
   - GameController observes and updates UI accordingly

### 🧱 SOLID Principles Implementation

#### Single Responsibility Principle (SRP)
- `WordRepository`: Only handles word storage/retrieval
- `GameEngine`: Only manages game logic and state
- `GameController`: Only coordinates UI ↔ business logic
- `GuessinggameWindow`: Only handles GTK widget management

#### Open/Closed Principle (OCP)
- New word repositories can be added without modifying existing code
- Different UI implementations can be created without changing game logic

#### Liskov Substitution Principle (LSP)
- Any `WordRepository` implementation can replace `StaticWordRepository`
- Interface contracts are properly maintained

#### Interface Segregation Principle (ISP)
- Small, focused interfaces (`WordRepository` has only 2 methods)
- Clients depend only on methods they use

#### Dependency Inversion Principle (DIP)
- High-level `GameEngine` depends on `WordRepository` abstraction
- Concrete `StaticWordRepository` implements the abstraction
- No direct dependencies on concrete classes from high-level modules

## 📁 Code Structure

```
src/
├── word-repository.h/c              # WordRepository interface
├── static-word-repository.h/c       # Concrete implementation with 10 words
├── game-engine.h/c                  # Core game logic with state management
├── game-controller.h/c              # MVC controller for UI coordination
├── guessinggame-window.h/c          # GTK window with UI management
├── guessinggame-window.ui           # UI layout definition
├── guessinggame-application.h/c     # Application class
├── main.c                           # Entry point
└── meson.build                      # Build configuration
```

### Component Responsibilities

#### `WordRepository` Interface
- **Purpose**: Abstract interface for word data sources
- **Benefits**: Enables testing with mock repositories, future extensibility
- **Pattern**: Repository Pattern + Dependency Inversion

#### `StaticWordRepository`
- **Purpose**: Concrete implementation with predefined words
- **Words**: apple, banana, orange, grape, mango, cherry, strawberry, blueberry, watermelon, pineapple
- **Features**: Random word selection, proper memory management

#### `GameEngine`
- **Purpose**: Core business logic and state management
- **States**: READY, PLAYING, WON, LOST
- **Features**: 
  - Case-insensitive word comparison
  - Real-time guess tracking
  - Signal emission for state changes
  - Comprehensive error handling

#### `GameController`
- **Purpose**: Mediate between UI and business logic
- **Benefits**: 
  - Testable without UI dependencies
  - Reusable across different UI implementations
  - Clean separation of concerns

#### `GuessinggameWindow`
- **Purpose**: GTK/libadwaita UI management
- **Features**:
  - Modern libadwaita styling
  - Responsive button states
  - Keyboard shortcuts (Enter to guess)
  - Focus management

## 🚀 Building & Running

### Prerequisites
```bash
sudo apt install meson ninja-build libgtk-4-dev libadwaita-1-dev
```

### Build Process
```bash
meson setup builddir
meson compile -C builddir
./builddir/guessinggame
```

### Alternative Build (if meson unavailable)
```bash
# From project root
cd src
gcc -o guessinggame *.c `pkg-config --cflags --libs gtk4 libadwaita-1`
./guessinggame
```

## 🎮 How to Play

1. **Start**: Click "Start Game" to begin
2. **Type**: Enter your guess in the text field
3. **Submit**: Click "Guess!" or press Enter
4. **Result**: See immediate feedback
5. **Continue**: Start new game or reset

## 🧪 Code Quality Features

### Memory Management
- Proper GObject lifecycle management
- Automatic cleanup with `g_clear_object()` and `g_clear_pointer()`
- No memory leaks through RAII-style patterns

### Error Handling
- Comprehensive parameter validation with `g_return_if_fail()`
- Graceful degradation for edge cases
- Clear error messages and warnings

### Documentation
- Full GTK-Doc style comments
- Clear parameter descriptions
- Transfer annotations for memory management

### Signals & Threading
- Proper GObject signal usage
- Type-safe signal connections
- Clean signal handler disconnection

## 🔧 Extension Points

### Adding New Word Sources
```c
// Implement WordRepository interface
typedef struct _FileWordRepository FileWordRepository;
struct _FileWordRepository {
    GObject parent_instance;
    char *filename;
};

// Implement interface methods
static const char* file_word_repository_get_random_word(WordRepository *self);
static guint file_word_repository_get_word_count(WordRepository *self);
```

### Adding Game Modes
```c
// Extend GameEngine with difficulty levels
typedef enum {
    DIFFICULTY_EASY,
    DIFFICULTY_HARD
} GameDifficulty;

// Add to GameEngine
void game_engine_set_difficulty(GameEngine *self, GameDifficulty difficulty);
```

### Custom UI Implementations
```c
// Create new controller with different UI update functions
GameController *controller = game_controller_new(engine);
game_controller_set_display_label(controller, my_custom_display_updater, my_widget);
```

## 🎯 Learning Outcomes

This project demonstrates:
- **Professional C development** with modern practices
- **Object-oriented design** using GObject
- **Clean architecture** with proper separation of concerns
- **Design patterns** in real-world scenarios
- **GNOME development** with GTK4 and libadwaita
- **Build systems** with Meson
- **Documentation** and code organization

## 📝 Notes for Developers

- All code follows GNU coding standards
- GObject conventions are strictly maintained
- UI is fully accessible and keyboard-navigable
- Code is designed for maintainability and extensibility
- Comprehensive error handling throughout
- Memory-safe with proper cleanup

This implementation serves as an excellent reference for:
- GNOME application development
- C programming best practices
- Software architecture principles
- Design pattern implementation
- Professional code organization

## 📄 License

GPL-3.0-or-later - See COPYING file for details.

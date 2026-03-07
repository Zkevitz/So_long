# So_long 🎮

> *My first 2D game with miniLibX — a 42 School project*

# 📖 About

**So_long** is a small 2D game project from the 42 School Common Core. The goal is to build a functional top-down game from scratch in C, using only the **miniLibX** graphics library. The player must collect all collectibles on the map before reaching the exit, navigating through walls on a tile-based grid. The project covers window management, sprite rendering, keyboard events, map parsing, and pathfinding validation.

---

## 🗂️ Project Structure

```
So_long/
├── src/            # Source code (game logic, rendering, events, parsing)
├── img/            # Sprite images (.xpm textures)
├── map.ber         # Sample valid map
├── map2.ber        # Second sample map
├── empty.ber       # Edge-case map (for testing)
├── so_long.h       # Main header file
├── get_next_line.h # GNL header (used for map parsing)
└── Makefile        # Build system
```

---

## 🗺️ Map Format (.ber)

The program takes a `.ber` file as its only argument. The map defines the game world using the following characters:

| Character | Meaning |
|-----------|---------|
| `1` | Wall |
| `0` | Empty floor |
| `P` | Player starting position |
| `C` | Collectible |
| `E` | Exit |

### Map Rules
- The map must be **rectangular** and **fully enclosed by walls** (`1`)
- Exactly **one player** (`P`) and **one exit** (`E`) must be present
- At least **one collectible** (`C`) must be present
- A **valid path** must exist from the player to all collectibles and to the exit (flood-fill validation)
- The file must have the `.ber` extension

---

## ⚙️ Installation & Build

### Prerequisites

**Linux:**
```bash
sudo apt-get install libx11-dev libxext-dev
```

**macOS:**
- Requires OpenGL and AppKit (included by default)

### Build

```bash
git clone https://github.com/Zkevitz/So_long.git
cd So_long
make
```

### Run

```bash
./so_long map.ber
```

---

## 🎮 Controls

| Key | Action |
|-----|--------|
| `W` / `↑` | Move up |
| `S` / `↓` | Move down |
| `A` / `←` | Move left |
| `D` / `→` | Move right |
| `ESC` | Quit the game |

Every move increments a counter displayed in the terminal.

---

## ✅ Features

- **Tile-based 2D rendering** — sprites rendered on a grid using `.xpm` images
- **Map parsing & validation** — checks shape, characters, enclosure, and path validity
- **Flood-fill algorithm** — ensures all collectibles and the exit are reachable from the player
- **Move counter** — prints the number of moves to the standard output after each step
- **Clean exit** — pressing ESC or closing the window exits without leaks

---

## 🛠️ Technical Details

- Written in **C** following the 42 Norm
- Uses **miniLibX** for window creation, image rendering, and keyboard hooks
- Map parsing relies on a custom implementation of **get_next_line**
- Sprites are loaded from `.xpm` files stored in the `img/` folder
- Memory is fully freed on exit — no leaks

---

## 📚 Resources

- [miniLibX Documentation](https://harm-smits.github.io/42docs/libs/minilibx/getting_started.html)
- [42 Docs](https://harm-smits.github.io/42docs/)

---

## 👤 Author

**Zkevitz** — [GitHub](https://github.com/Zkevitz)

*42 School project — So_long*

# Pokemon-Strategy-Game
A two-player, turn-based Pokémon strategy game written in C. Move, switch Pokémon, and attack within range on a 10×10 board.

## How to compile
```
gcc -Wall -Werror -Wextra *.c -o project
```

## How to run
```
./project
```
Run it in the folder that contains `types.txt`, `moves.txt` and `pokemon.txt`.

## How to play
Each round both players choose: 1 - Attack, 2 - Change Pokemon, 3 - Move.
A move can go 1–3 cells. Physical attacks have range 2, special attacks range 4.
The game ends when one player has no Pokemon left.
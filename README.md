# <Happy Coding>

<!--
Program Design (I) — Final Project (Snake) · NCKU CSIE
HOW TO USE THIS TEMPLATE:
  1. Rename this file to README.md and put it at the root of your GitHub repo.
  2. Replace every <...> placeholder with your own content.
  3. Delete the hint lines in (parentheses) and these comment blocks before you submit.
  4. Everything in this file MUST be written in English.
-->

之後再改，好開心

## TODO:

- feat: 
  - [X] die
  - [X] map objects: food, wall, ... should be placed in dedicated layers
  - [X] better tick mechnism: handle it cleaner than the current inverval-- approach, while allowing the boost effect to be implemented cleaner
  - [ ] random placing and `GameState::snake_clear()`: check for colliison in the entire layer(bool)
- clean up: 
  - [ ] organize the chaotic variable naming (x, y, w, h, row, col, ...)
  - [ ] make modifying args eaiser
- refactor
  - [ ] decide where every class, struct, function should go **discussion required**
- platform:
  - [X] better input(input buffer)
  - [ ] move functions about draw to here
- check
  - [X] valid snake body
- major
  - [ ] proper error handling

# Walkthrough - Enemy Implementation (Re-run)

I have re-implemented the `Enemy`, `Boss`, and `EnemyFactory` classes as requested.

## Changes

### 1. Character Class Updates (`header/characterClasses.hpp`)
- Ensured `Attributes` struct and `elementalType` typedef are defined.
- Verified protected access modifiers and `setElementalType` method.

### 2. Enemy Class (`header/Enemy.hpp`, `src/Enemy.cpp`)
- Re-created files.
- Implements logic for 3 Combat Classes (Ranger, Knight, Sorcerer) and 3 Ranks.
- `Boss` class inherits from `Enemy`.

### 3. EnemyFactory Class (`header/EnemyFactory.hpp`, `src/EnemyFactory.cpp`)
- Re-created files.
- `generateEnemy` returns random Enemy or Boss.
- `assignElement` assigns random element.

## Verification
- Successfully compiled the files using `g++`.

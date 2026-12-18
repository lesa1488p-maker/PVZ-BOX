This test is compiled with C++17 and warnings-as-errors:

```sh
g++ -std=c++17 -Wall -Wextra -Werror -I pvz-src/Lawn tests/gear_effects_test.cpp -o gear_effects_test
./gear_effects_test
```

It tests deterministic calculations only; it does not exercise the game engine.
- Compile with:

```bash
 emcc main.c -s -sASYNCIFY -sASYNCIFY_IMPORTS='["emscripten_asm_const_int"]' -sEXPORTED_FUNCTIONS='["_main"]' -sEXPORTED_RUNTIME_METHODS='["ccall", "cwrap"]' -o main.js
```

- Launch with `live-server .` or with `npx serve`. Then click on the html file.
Here is my html for everything that follow:
```html
<!doctype html>
<html lang="en-us">
  <head>
    <meta charset="utf-8">
    <meta http-equiv="Content-Type" content="text/html; charset=utf-8">
    <title>Emscripten-Generated Code</title>
    <style>
      div {
        font-size: 30px;
        text-align: left;
        color: orange;
      }
	  #output {
		  background: black;
		  color: lime;
		  padding: 10px;
		  border: 2px dashed red;
		  min-height: 40px;
	  }

    </style>
  </head>
  <body>
  
	<input id="rep" type="text">
	<button id="button">Go</button>
    
    <textarea id="output" rows="8"></textarea>

    <script type='text/javascript'>
      var outputElement = document.getElementById('output');
      if (outputElement) outputElement.value = ''; // clear browser cache

      window.Module = {
        print(...args) {
          console.log(...args);

          if (outputElement) {
            var text = args.join(' ');
            outputElement.value += text + "\n";
            outputElement.scrollTop = outputElement.scrollHeight; // focus on bottom
          }
        }
      };

    </script>
    <script async type="text/javascript" src="main.js"></script>
  </body>
</html>
```
Here is a simple exemple of code causing an infinite loop with a popup until you click on cancel:
```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main (int argc, char **argv){
	int rep=1;

	printf("rep = %d\n", rep);

	scanf("%d", &rep);
	printf("rep = %d\n", rep);

	return 0;
}
```
Here is the code to get rid of this loop:
```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <emscripten.h>

int main (int argc, char **argv){
	int rep=1;

	printf("rep = %d\n", rep);
	
	rep = EM_ASM_INT({
		return Asyncify.handleSleep(function(wakeUp) {
			const result = prompt("Votre choix ?");
			wakeUp(parseInt(result));
		});
	});
	
	printf("rep = %d\n", rep);

		
    return 0;
}
```
Let's try to get multiple input:
```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <emscripten.h>

int main (int argc, char **argv){
	int rep=1;

	printf("rep = %d\n", rep);

	while(rep){	
	
		rep = EM_ASM_INT({
			return Asyncify.handleSleep(function(wakeUp) {
						const result = prompt("Votre choix ?");
						wakeUp(parseInt(result));
			});
		});
		printf("rep = %d\n", rep);
	}
		
    return 0;
}
```
The display won't update. A timeout must be added:
```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <emscripten.h>

int main (int argc, char **argv){
	int rep=1;

	printf("rep = %d\n", rep);

	while(rep){	
	
		rep = EM_ASM_INT({
			return Asyncify.handleSleep(function(wakeUp) {
				setTimeout(function() {
					const result = prompt("Votre choix ?");
					wakeUp(parseInt(result));
				}, 50);
			});
		});
		printf("rep = %d\n", rep);
	}
		
    return 0;
}
```
Now we only need to get rid of the pop up. Here is my final code:
```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <emscripten.h>

int main (int argc, char **argv){
	int rep=1;

	printf("rep = %d\n", rep);

	while(rep){	
	
		rep = EM_ASM_INT({
			return Asyncify.handleSleep(function(wakeUp) {
					document.getElementById('button').addEventListener("click", function() {
						var result = document.getElementById("rep").value;
						wakeUp(parseInt(result));
					}, { once: true });
			});
		});
		printf("rep = %d\n", rep);
	}
		
    return 0;
}
```
To compile:
```bash
 emcc main.c -s -sASYNCIFY -sASYNCIFY_IMPORTS='["emscripten_asm_const_int"]' -sEXPORTED_FUNCTIONS='["_main"]' -sEXPORTED_RUNTIME_METHODS='["ccall", "cwrap"]' -o main.js
```
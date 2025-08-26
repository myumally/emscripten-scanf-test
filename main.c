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
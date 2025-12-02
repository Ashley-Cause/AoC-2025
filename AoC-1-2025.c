#include <stdio.h>
#include <stdlib.h>
#include <assert.h>


int decrypt_sequence(void);
int dial(int pos);

int main(int argc, char* argv[]) {
    
    int zeroes = decrypt_sequence();

    printf("The dial points at 0 %d times.", zeroes);

    return 0;
}

int decrypt_sequence(void) {
    char input[10];
    int dir, from_zero, size, past, pos = 50, newpos, zs = 0;
    printf("The dial starts by pointing at 50.\n");
    while (scanf("%s", input) == 1 && (int)*input != EOF) {
   
        dir = (input[0] == 'R' ? 1 : -1);
        size = atoi(input + 1);


        zs += size / 100;
        size = size % 100;

        // size < 100

        from_zero = pos == 0;
        pos += dir * size;
        newpos = dial(pos);
        
        past = !((0 <= pos && pos <= 100) || from_zero);

        zs += past; // add a zero if dial turns past 0.

        printf("The dial is rotated %s to point at %d", input, newpos);
        if (size / 100 + past) printf("; during this rotation, it points at 0 %d time%c", size / 100 + past, size / 100 + past> 1 ? 's' : '\0');
        printf(".\n");
        zs += (newpos == 0);

        pos = newpos;
    }

    return zs;
}

int dial(int pos) {
    int mod = (pos % 100);
    return (mod >= 0 ? 0 : 100) + mod;
}

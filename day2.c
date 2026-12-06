#include <stddef.h>
#include <stdio.h>
#include <assert.h>

const char COLOR_TABLE[] = {
        'r','o','y','g','b','v', 'r', 'o'
};


char GetColorAt(size_t pos){
    return COLOR_TABLE[pos % (sizeof(COLOR_TABLE))];
}

int GetColorPositionInTable(char color){

    for(int i = 0; i < sizeof(COLOR_TABLE); i++){
        if(color == COLOR_TABLE[i]){
            return i;
        }
    }

    return -1;
}

size_t GetDistanceFromNextAt(size_t position, char desiredColor) {
    position %= sizeof(COLOR_TABLE);

    int colorPos = GetColorPositionInTable(desiredColor);

    int dist = position - colorPos;

    if(dist < 0) { dist = -dist; }

    if(dist == 0){
        return sizeof(COLOR_TABLE);
    }
    if(colorPos < position){
        return sizeof(COLOR_TABLE) - dist;
    }

    return dist;
}


char Program[0xFFFF] = {0};


size_t GetProgramDistance(char* program){

    size_t distanceTravelled = 0;

    char c;

    for(size_t i = 0; c = program[i]; i++){
        distanceTravelled += GetDistanceFromNextAt(distanceTravelled, c);
    }

    return distanceTravelled;
    
}

int main(int argc, char* argv[]){
    
    FILE* file = fopen("day2.txt", "r");
    fgets(Program, sizeof(Program), file);
    fclose(file);


    printf("%s%llu\n", "Distance Travelled: ", GetProgramDistance(Program));

    return 0;
}
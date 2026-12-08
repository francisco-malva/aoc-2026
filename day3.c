#include <stdio.h>
#include <math.h>

char Grid[0xFF][0xFF] = {0};

unsigned short GridWidth, GridHeight;

size_t SquareCount = 0;


double DistanceBetweenPoints(size_t x1, size_t y1, size_t x2, size_t y2){
    return sqrt((y2 - y1) * (y2 - y1) + (x2 - x1) * (x2 - x1));
}

int main(int argc, char *argv[])
{
    FILE *file = fopen("day3.txt", "r");
    
    for(size_t i = 0; i < sizeof(Grid) / sizeof(Grid[0]); i++)
    {
        if(!fgets(Grid[i], sizeof(Grid[i]), file)){
            break;
        }
        ++GridHeight;
        if(i == 0)
        {
            GridWidth = strlen(Grid[i]);
        }
    }
    fclose(file);

    for(size_t y = 0; y < GridHeight; y++)
    {
        for(size_t x = 0; x < GridWidth; x++)
        {

            if(Grid[y][x] != '#')
            {
                continue;
            }
            for(size_t y1 = 0; y1 < GridHeight; y1++)
            {
                for(size_t x1 = 0; x1 < GridWidth; x1++)
                {
                    if((x == x1 && y == y1) || Grid[y1][x1] != '#')
                    {
                        continue;
                    }
                    for(size_t y2 = 0; y2 < GridHeight; y2++)
                    {
                        for(size_t x2 = 0; x2 < GridWidth; x2++)
                        {
                            if((x == x2 && y == y2) || (x1 == x2 && y1 == y2) || Grid[y2][x2] != '#')
                            {
                                continue;
                            }
                            for(size_t y3 = 0; y3 < GridHeight; y3++)
                            {
                                for(size_t x3 = 0; x3 < GridWidth; x3++)
                                {
                                    if((x == x3 && y == y3) || (x1 == x3 && y1 == y3) || (x2 == x3 && y2 == y3) || Grid[y3][x3] != '#')
                                    {
                                        continue;
                                    }
                                    

                                    double d1 = DistanceBetweenPoints(x, y, x1, y1);
                                    double d2 = DistanceBetweenPoints(x, y, x2, y2);
                                    double d3 = DistanceBetweenPoints(x1, y1, x3, y3);
                                    double d4 = DistanceBetweenPoints(x2, y2, x3, y3);

                                    if(d1 == d2 && d2 == d3 && d3 == d4)
                                    {
                                        ++SquareCount;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    printf("SquareCount: %zu\n", SquareCount);

    
    
    return 0;
}
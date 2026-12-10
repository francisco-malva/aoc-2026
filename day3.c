#include <stdio.h>
#define _USE_MATH_DEFINES
#include <math.h>
#include <float.h>
#include <stdbool.h>




char Grid[0xFF][0xFF] = {0};

unsigned short GridWidth, GridHeight;


double DistanceBetweenPoints(size_t x1, size_t y1, size_t x2, size_t y2){
    return sqrt((y2 - y1) * (y2 - y1) + (x2 - x1) * (x2 - x1));
}

double AngleBetweenPoints(size_t x1, size_t y1, size_t x2, size_t y2, size_t x3, size_t y3, size_t x4, size_t y4){
    
    size_t dx1 = x2 - x1;
    size_t dy1 = y2 - y1;

    size_t dx2 = x4 - x3;
    size_t dy2 = y4 - y3;

    double dot = dx1 * dx2 + dy1 * dy2;
    double mag1 = sqrt(dx1 * dx1 + dy1 * dy1);

    double mag2 = sqrt(dx2 * dx2 + dy2 * dy2);

    return acos(dot / (mag1 * mag2));
}


unsigned short PackPoint(unsigned char x, unsigned char y){
    return y * GridWidth + x;
}

void UnpackPoint(unsigned short point, unsigned char *x, unsigned char *y){
    *x = point % GridWidth;
    *y = point / GridWidth;
}


unsigned short squares[0xFFFFF][4] = {0};
size_t squareCount = 0;


#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define MIN(a, b) ((a) < (b) ? (a) : (b))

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


    unsigned short points[0xFFFF] = {0};

    size_t pointCount = 0;
 

    for(size_t y = 0; y < GridHeight; y++)
    {
        for(size_t x = 0; x < GridWidth; x++)
        {

            if(Grid[y][x] == '#')
            {
                points[pointCount++] = PackPoint(x, y);
            }
        }
    }


    

    for(size_t i1 = 0; i1 < pointCount; i1++)
    {
        unsigned char x1, y1;
        UnpackPoint(points[i1], &x1, &y1);
        for(size_t i2 = i1 + 1; i2 < pointCount; i2++)
        {
            if(i1 == i2)
            {
                continue;
            }

            unsigned char x2, y2;
            UnpackPoint(points[i2], &x2, &y2);
            
            double d12 = DistanceBetweenPoints(x1, y1, x2, y2);

            for(size_t i3 = i2 + 1; i3 < pointCount; i3++)
            {
                if(i1 == i3 || i2 == i3)
                {
                    continue;
                }

                unsigned char x3, y3;
                UnpackPoint(points[i3], &x3, &y3);
                double d13 = DistanceBetweenPoints(x1, y1, x3, y3);

                if(d12 != d13)
                {
                    continue;
                }

                for(size_t i4 = i3 + 1; i4 < pointCount; i4++)
                {
                    if(i1 == i4 || i2 == i4 || i3 == i4)
                    {
                        continue;
                    }

                    unsigned char x4, y4;
                    UnpackPoint(points[i4], &x4, &y4);

                    double d24 = DistanceBetweenPoints(x2, y2, x4, y4);                    
                    double d34 = DistanceBetweenPoints(x3, y3, x4, y4);

                    if((d12 + d13 + d34 + d24) != 4 * d12)
                    {
                        continue;
                    }

                    if(fabs(AngleBetweenPoints(x1, y1, x2, y2, x1, y1, x3, y3) - M_PI_2) > 0.00001)
                    {
                        goto notSquare;
                    }

                    if(fabs(AngleBetweenPoints(x2, y2, x1, y1, x2, y2, x4, y4) - M_PI_2) > 0.00001)
                    {
                        goto notSquare;
                    }

                    if(fabs(AngleBetweenPoints(x3, y3, x1, y1, x3, y3, x4, y4) - M_PI_2) > 0.00001)
                    {
                        goto notSquare;
                    }

                    if(fabs(AngleBetweenPoints(x4, y4, x2, y2, x4, y4, x3, y3) - M_PI_2) > 0.00001)
                    {
                        goto notSquare;
                    }


                    
                    size_t minY = MIN(MIN(y1, y2), MIN(y3, y4));
                    size_t maxY = MAX(MAX(y1, y2), MAX(y3, y4));

                    size_t minX = MIN(MIN(x1, x2), MIN(x3, x4));
                    size_t maxX = MAX(MAX(x1, x2), MAX(x3, x4));

                    if(maxY - minY <= 0 || maxX - minX <= 0)
                    {
                        continue;
                    }
                    
                    
                    squares[squareCount][0] = PackPoint(x1, y1);
                    squares[squareCount][1] = PackPoint(x2, y2);
                    squares[squareCount][2] = PackPoint(x3, y3);
                    squares[squareCount][3] = PackPoint(x4, y4);
                    squareCount++;

                    notSquare:;
                }
            }
        }

    }
    printf("SquareCount: %zu\n", squareCount);

    for(size_t i = 0; i < squareCount; i++)
    {
        unsigned char x1, y1, x2, y2, x3, y3, x4, y4;
        UnpackPoint(squares[i][0], &x1, &y1);
        UnpackPoint(squares[i][1], &x2, &y2);
        UnpackPoint(squares[i][2], &x3, &y3);
        UnpackPoint(squares[i][3], &x4, &y4);

        printf("Square %zu: (%u,%u), (%u,%u), (%u,%u), (%u,%u)\n", i + 1, x1, y1, x2, y2, x3, y3, x4, y4);
    }
    
    
    return 0;
}
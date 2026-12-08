#include <stddef.h>
#include <stdio.h>
#include <assert.h>
#include <string.h>
#include <stdbool.h>

const char COLOR_TABLE[] = {
    'r', 'o', 'y', 'g', 'b', 'v'};

char GetColorAt(size_t pos)
{
    return COLOR_TABLE[pos % (sizeof(COLOR_TABLE))];
}

int GetColorPositionInTable(char color)
{

    for (int i = 0; i < sizeof(COLOR_TABLE); i++)
    {
        if (color == COLOR_TABLE[i])
        {
            return i;
        }
    }

    return -1;
}

size_t GetDistanceFromNextAt(size_t position, char desiredColor)
{
    position %= sizeof(COLOR_TABLE);

    int colorPos = GetColorPositionInTable(desiredColor);

    int dist = position - colorPos;

    if (dist < 0)
    {
        dist = -dist;
    }

    if (dist == 0)
    {
        return sizeof(COLOR_TABLE);
    }
    if (colorPos < position)
    {
        return sizeof(COLOR_TABLE) - dist;
    }

    return dist;
}



size_t GetProgramDistance(char *program)
{

    size_t distanceTravelled = 0;

    char c;

    for (size_t i = 0; c = program[i]; i++)
    {
        distanceTravelled += GetDistanceFromNextAt(distanceTravelled, c);
    }

    return distanceTravelled;
}

int main(int argc, char *argv[])
{
    char Program[0xFFFF] = {0};

    FILE *file = fopen("day2.txt", "r");
    fgets(Program, sizeof(Program), file);
    fclose(file);

    printf("%s%llu\n", "Distance Travelled: ", GetProgramDistance(Program));

    size_t programSize = strlen(Program);

    
    unsigned short colorCounts[sizeof(COLOR_TABLE)] = {0};

    for(size_t i = 0; i < programSize; i++)
    {
        char color = Program[i];
        int colorPos = GetColorPositionInTable(color);
        assert(colorPos >= 0);
        colorCounts[colorPos]++;
    }

    size_t position = 0;
    while (memcmp(colorCounts, (unsigned short[sizeof(COLOR_TABLE)]){0}, sizeof(colorCounts)) != 0)
    {
        size_t colorToUseIdx;
        size_t maxDistance = 0;

        for(size_t j = 0; j < sizeof(COLOR_TABLE); j++)
        {
            size_t dist = GetDistanceFromNextAt(position, COLOR_TABLE[j]);
            if (colorCounts[j] > 0 && dist > maxDistance)
            {
                colorToUseIdx = j;
                maxDistance = dist;
            }
        }

        colorCounts[colorToUseIdx]--;
        position += maxDistance;

    }

    printf("%s%llu\n", "Distance Travelled (sorted): ", position);
    return 0;
}
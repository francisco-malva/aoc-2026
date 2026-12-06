#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

#define MAX_ENTRY_COUNT (0xFFFF)
struct Entry {
    int Number;
    int Count;
} typedef Entry;

Entry Entries[MAX_ENTRY_COUNT] = {0};
size_t EntryCount = 0;

Entry* GetEmptyEntry(void){

    if(EntryCount >= MAX_ENTRY_COUNT){
        return 0;
    }
    
    Entry* entry = Entries + EntryCount;

    EntryCount++;

    return entry;
}

Entry* GetEntryByNum(int number){

    for(size_t i = 0; i < EntryCount; i++){

        if(Entries[i].Number == number){

            return Entries + i;
        }
    }

    return NULL;
}


int EntryCmp(const void* a, const void* b){
    Entry* entryA = (Entry*)a;
    Entry* entryB = (Entry*)b;
    return entryB->Count - entryA->Count;
}

int main(int argc, const char* argv[]){

    FILE* file = fopen("day1.txt", "r");

    if(!file){
        return 1;
    }

    char line[256] = {0};

    while(fgets(line, sizeof(line), file)){
        int num = atoi(line);

        Entry* entry;

        if(entry = GetEntryByNum(num)){
            entry->Count++;
        }
        else{

            entry = GetEmptyEntry();

            assert(entry);

            entry->Number = num;
            entry->Count = 1;
        }
    }

    fclose(file);


    qsort(Entries, EntryCount, sizeof(Entry), EntryCmp);

    //Part 1
    printf("%d\n", Entries[0].Number * Entries[1].Number * Entries[2].Number);

    //Part 2
    printf("%d\n", Entries[EntryCount - 1].Number * Entries[EntryCount - 2].Number * Entries[EntryCount - 3].Number);
    return 0;
}
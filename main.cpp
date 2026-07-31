#include <iostream>
#include <unistd.h>

#define FREE true
#define NOT_FREE false
#define NO_FREE_BLOCK nullptr

using namespace std;

static inline size_t align(size_t n) {
    return (n + sizeof(void*) - 1) & ~(sizeof(void*) - 1);
}

struct Block {
    size_t size;
    bool is_free;
    Block* next;
    Block* prev;
};

static Block* heapStart = nullptr;
static Block* top = nullptr;

static Block* getBlock(void* ptr) {
    return ((Block*)ptr) - 1;
}

static void _free(void* ptr);

static bool canMerge(Block* block) {
    return block && block->next && block->next->is_free;
}

static void merge(Block* block) {
    if (!canMerge(block))
        return;

    Block* next = block->next;

    block->size += sizeof(Block) + next->size;
    block->next = next->next;

    if (block->next)
        block->next->prev = block;

    if (top == next)
        top = block;
}

static Block* firstFit(size_t size) {
    for (Block* current = heapStart; current; current = current->next) {
        if (current->is_free && current->size >= size)
            return current;
    }

    return nullptr;
}

static Block* bestFit(size_t size) {
    Block* best = nullptr;

    for (Block* current = heapStart; current; current = current->next) {
        if (current->is_free && current->size >= size) {
            if (!best || current->size < best->size)
                best = current;
        }
    }

    return best;
}

static Block* requestFromOS(size_t size) {

    size_t totalSize = align(size + sizeof(Block));

    Block* block = (Block*)sbrk(totalSize);

    if (block == (void*)-1)
        return nullptr;

    block->size = totalSize - sizeof(Block);
    block->is_free = NOT_FREE;
    block->next = nullptr;
    block->prev = top;

    if (top)
        top->next = block;

    top = block;

    if (!heapStart)
        heapStart = block;

    return block;
}

static bool canSplit(Block* block, size_t size) {
    return block->size >= size + sizeof(Block) + 8;
}

static void split(Block* block, size_t size) {

    Block* newBlock = (Block*)((char*)(block + 1) + size);

    newBlock->size = block->size - size - sizeof(Block);
    newBlock->is_free = FREE;

    newBlock->next = block->next;
    newBlock->prev = block;

    if (newBlock->next)
        newBlock->next->prev = newBlock;

    block->next = newBlock;
    block->size = size;
}

void* _malloc(size_t size) {

    if (size == 0)
        return nullptr;

    size = align(size);

    Block* block = firstFit(size);     // or bestfit

    if (block) {

        if (canSplit(block, size))
            split(block, size);

        block->is_free = NOT_FREE;

        return (void*)(block + 1);
    }

    block = requestFromOS(size);

    if (!block)
        return nullptr;

    return (void*)(block + 1);
}

static void _free(void* ptr) {

    if (!ptr)
        return;

    Block* block = getBlock(ptr);

    block->is_free = FREE;

    if (canMerge(block))
        merge(block);

    if (block->prev && canMerge(block->prev))
        merge(block->prev);
}


int main(){
    
}

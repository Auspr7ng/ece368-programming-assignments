#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include "pa5.h"

typedef struct {
    int vertex;
    int dist;
} HeapNode;

typedef struct {
    HeapNode *data;
    int size;
    int capacity;
} MinHeap;

static int board_index(River *river, Board board)
{
    int offset = (river->rows - 1) * river->cols;

    if (board.type == VERTICAL) {
        if (board.r2 != board.r1 + 1 || board.c1 != board.c2) {
            return -1;
        }
        if (board.r1 < 0 || board.r1 >= river->rows - 1 || board.c1 < 0 || board.c1 >= river->cols) {
            return -1;
        }
        return board.r1 * river->cols + board.c1;
    }

    if (board.r1 != board.r2 || board.c2 != board.c1 + 1) {
        return -1;
    }
    if (board.r1 < 0 || board.r1 >= river->rows || board.c1 < -1 || board.c1 >= river->cols) {
        return -1;
    }
    return offset + board.r1 * (river->cols + 1) + (board.c1 + 1);
}

static int is_existing_board(River *river, Board board)
{
    if (board.type != VERTICAL) {
        return 0;
    }
    if (board.r2 != board.r1 + 1 || board.c1 != board.c2) {
        return 0;
    }
    if (board.r1 < 0 || board.r1 >= river->rows - 1 || board.c1 < 0 || board.c1 >= river->cols) {
        return 0;
    }
    return river->grid[board.r1][board.c1] == '1';
}

static int is_end_board(River *river, Board board)
{
    return board.type == HORIZONTAL && board.c1 == river->cols - 1 && board.c2 == river->cols;
}

static int push(MinHeap *heap, int vertex, int dist)
{
    int index;

    if (heap->size == heap->capacity) {
        int new_capacity = heap->capacity == 0 ? 64 : heap->capacity * 2;
        HeapNode *new_data = realloc(heap->data, new_capacity * sizeof(*new_data));
        if (new_data == NULL) {
            return 0;
        }
        heap->data = new_data;
        heap->capacity = new_capacity;
    }

    index = heap->size;
    heap->size++;
    while (index > 0) {
        int parent = (index - 1) / 2;
        if (heap->data[parent].dist <= dist) {
            break;
        }
        heap->data[index] = heap->data[parent];
        index = parent;
    }
    heap->data[index].vertex = vertex;
    heap->data[index].dist = dist;

    return 1;
}

static HeapNode pop(MinHeap *heap)
{
    HeapNode result = heap->data[0];
    HeapNode last = heap->data[heap->size - 1];
    int index = 0;

    heap->size--;
    while (index * 2 + 1 < heap->size) {
        int child = index * 2 + 1;
        if (child + 1 < heap->size &&
            heap->data[child + 1].dist < heap->data[child].dist) {
            child++;
        }
        if (heap->data[child].dist >= last.dist) {
            break;
        }
        heap->data[index] = heap->data[child];
        index = child;
    }
    if (heap->size > 0) {
        heap->data[index] = last;
    }

    return result;
}

static void possible_neighbors(River *river, int row, int col, int current, int *neighbors, int *count)
{
    Board candidate;
    int index;

    if (col >= 0 && col < river->cols && row > 0) {
        candidate = build_board(row - 1, col, row, col, VERTICAL);
        index = board_index(river, candidate);
        if (index != current) {
            neighbors[*count] = index;
            (*count)++;
        }
    }

    if (col >= 0 && col < river->cols && row < river->rows - 1) {
        candidate = build_board(row, col, row + 1, col, VERTICAL);
        index = board_index(river, candidate);
        if (index != current) {
            neighbors[*count] = index;
            (*count)++;
        }
    }

    if (row >= 0 && row < river->rows && col >= 0 && col <= river->cols) {
        candidate = build_board(row, col - 1, row, col, HORIZONTAL);
        index = board_index(river, candidate);
        if (index != current) {
            neighbors[*count] = index;
            (*count)++;
        }
    }

    if (row >= 0 && row < river->rows && col >= -1 && col < river->cols) {
        candidate = build_board(row, col, row, col + 1, HORIZONTAL);
        index = board_index(river, candidate);
        if (index != current) {
            neighbors[*count] = index;
            (*count)++;
        }
    }
}

static int get_neighbors(River *river, Board board, int current, int *neighbors)
{
    int count = 0;

    possible_neighbors(river, board.r1, board.c1, current, neighbors, &count);
    possible_neighbors(river, board.r2, board.c2, current, neighbors, &count);

    return count;
}

static int rebuild_path(int *prev, Board *boards, int end, Board **path, int *path_len)
{
    int count = 0;
    int current = end;
    Board *result;

    while (current != -1) {
        count++;
        current = prev[current];
    }

    result = malloc(count * sizeof(*result));
    if (result == NULL) {
        return 0;
    }

    current = end;
    for (int index = count - 1; index >= 0; index--) {
        result[index] = boards[current];
        current = prev[current];
    }

    *path = result;
    *path_len = count;
    return 1;
}

int shortest_path(River *river, int start_row, Board **path, int *path_len)
{
    const int inf = INT_MAX;
    int num_boards = 0;
    Board *boards;
    int *dist;
    int *prev;
    int start;
    int end = -1;
    MinHeap heap = {NULL, 0, 0};

    if (path != NULL) {
        *path = NULL;
    }
    if (path_len != NULL) {
        *path_len = 0;
    }
    if (river == NULL || start_row < 0 || start_row >= river->rows) {
        return -1;
    }

    boards = build_boards(river, &num_boards);
    if (boards == NULL) {
        return -1;
    }

    dist = malloc(num_boards * sizeof(*dist));
    prev = malloc(num_boards * sizeof(*prev));
    if (dist == NULL || prev == NULL) {
        free(dist);
        free(prev);
        free(boards);
        return -1;
    }

    for (int index = 0; index < num_boards; index++) {
        dist[index] = inf;
        prev[index] = -1;
    }

    start = board_index(river, build_board(start_row, -1, start_row, 0, HORIZONTAL));
    dist[start] = 0;
    if (!push(&heap, start, 0)) {
        free(dist);
        free(prev);
        free(boards);
        return -1;
    }

    while (heap.size > 0) {
        HeapNode node = pop(&heap);
        int neighbors[8];
        int count;

        if (node.dist != dist[node.vertex]) {
            continue;
        }

        if (is_end_board(river, boards[node.vertex])) {
            end = node.vertex;
            break;
        }

        count = get_neighbors(river, boards[node.vertex], node.vertex, neighbors);
        for (int index = 0; index < count; index++) {
            int next = neighbors[index];
            int cost;
            int new_dist;

            if (next < 0) {
                continue;
            }

            if (is_existing_board(river, boards[next])) {
                cost = 0;
            } else if (boards[next].type != boards[node.vertex].type) {
                cost = 1;
            } else {
                continue;
            }
            new_dist = dist[node.vertex] + cost;
            if (new_dist < dist[next]) {
                dist[next] = new_dist;
                prev[next] = node.vertex;
                if (!push(&heap, next, new_dist)) {
                    free(heap.data);
                    free(dist);
                    free(prev);
                    free(boards);
                    return -1;
                }
            }
        }
    }

    free(heap.data);

    if (end == -1) {
        free(dist);
        free(prev);
        free(boards);
        return -1;
    }

    if (path != NULL && path_len != NULL) {
        if (!rebuild_path(prev, boards, end, path, path_len)) {
            free(dist);
            free(prev);
            free(boards);
            return -1;
        }
    }

    {
        int answer = dist[end];
        free(dist);
        free(prev);
        free(boards);
        return answer;
    }
}

int compute_turns(River *river, int *turns)
{
    const int inf = INT_MAX;
    int num_boards = 0;
    Board *boards;
    int *dist;
    MinHeap heap = {NULL, 0, 0};

    if (river == NULL || turns == NULL) {
        return 0;
    }

    boards = build_boards(river, &num_boards);
    if (boards == NULL) {
        return 0;
    }

    dist = malloc(num_boards * sizeof(*dist));
    if (dist == NULL) {
        free(boards);
        return 0;
    }

    for (int index = 0; index < num_boards; index++) {
        dist[index] = inf;
    }

    for (int row = 0; row < river->rows; row++) {
        int end = board_index(river, build_board(row, river->cols - 1, row, river->cols, HORIZONTAL));
        dist[end] = 0;
        if (!push(&heap, end, 0)) {
            free(heap.data);
            free(dist);
            free(boards);
            return 0;
        }
    }

    while (heap.size > 0) {
        HeapNode node = pop(&heap);
        int neighbors[8];
        int count;

        if (node.dist != dist[node.vertex]) {
            continue;
        }

        count = get_neighbors(river, boards[node.vertex], node.vertex, neighbors);
        for (int index = 0; index < count; index++) {
            int next = neighbors[index];
            int cost;
            int new_dist;

            if (next < 0) {
                continue;
            }

            if (is_existing_board(river, boards[node.vertex])) {
                cost = 0;
            } else if (boards[next].type != boards[node.vertex].type) {
                cost = 1;
            } else {
                continue;
            }

            new_dist = dist[node.vertex] + cost;
            if (new_dist < dist[next]) {
                dist[next] = new_dist;
                if (!push(&heap, next, new_dist)) {
                    free(heap.data);
                    free(dist);
                    free(boards);
                    return 0;
                }
            }
        }
    }

    for (int row = 0; row < river->rows; row++) {
        int start = board_index(river, build_board(row, -1, row, 0, HORIZONTAL));
        if (dist[start] == inf) {
            free(heap.data);
            free(dist);
            free(boards);
            return 0;
        }
        turns[row] = dist[start];
    }

    free(heap.data);
    free(dist);
    free(boards);
    return 1;
}

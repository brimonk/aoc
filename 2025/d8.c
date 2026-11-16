#include "common.h"

#define P1_CONNECTION_COUNT     10

typedef struct Position {
    i32 arr[3];
    struct Position **connections;
    u32 visited;
} Position;

typedef struct Distance {
    u32 p1;
    u32 p2;
    u32 distance;
} Distance;

int comp_distance(const void *a, const void *b)
{
    Distance *d1 = (Distance *)a;
    Distance *d2 = (Distance *)b;
    if (d1->distance < d2->distance) return -1;
    if (d1->distance > d2->distance) return  1;
    return 0;
}

i32 squarei32(i32 z)
{
    return z * z;
}

i32 ComputeDistanceBetween(Position *p, Position *q)
{
    i32 square_sum = 0;
    for (i32 i = 0; i < 3; i++) {
        square_sum += squarei32(p->arr[i] - q->arr[i]);
    }
    i32 distance = (i32)sqrt(square_sum);
    return distance;
}

bool HasDisconnectedBoxes(Position *positions)
{
    for (i32 i = 0; i < arrlen(positions); i++) {
        if (positions[i].connections == NULL) {
            return true;
        }
    }
    return false;
}

void SetVisited(Position *positions, bool visited)
{
    for (i32 i = 0; i < arrlen(positions); i++) {
        positions[i].visited = visited;
    }
}

i32 FindUnvisitedBox(Position *positions)
{
    for (i32 i = 0; i < arrlen(positions); i++) {
        if (!positions[i].visited) {
            return i;
        }
    }
    return -1;
}

bool IsInNetwork(Position *haystack, Position *needle)
{
    assert(haystack != NULL);
    assert(needle   != NULL);

    haystack->visited = true;

    if (haystack == needle) {
        return true;
    }

    bool found = false;
    for (i32 i = 0; !found && i < arrlen(haystack->connections); i++) {
        if (haystack->connections[i] == needle) {
            found = true;
        } else if (!haystack->connections[i]->visited) {
            found = IsInNetwork(haystack->connections[i], needle);
        }
    }
    return found;
}

i32 CountBoxesInCircuit(Position *position)
{
    i32 things = 1;
    position->visited = true;
    for (i32 i = 0; i < arrlen(position->connections); i++) {
        if (!position->connections[i]->visited) {
            things += CountBoxesInCircuit(position->connections[i]);
        }
    }
    return things;
}

void p1()
{
    i64 ans = 0;
	autofreelines char **lines = read_all_lines();
    autofreearr Position *boxes = NULL;

	for (i32 i = 0; i < arrlen(lines); i++) {
        Position p = { 0 };
        i32 j = 0;
        for (char *s = strtok(lines[i], ","); s; s = strtok(NULL, ",")) {
            p.arr[j++] = atoi(s);
        }
        arrput(boxes, p);
	}

    // NOTE Because I'm too dumb, I figured it might be reasonable to simply attempt to precompute
    // the distances between each box. It's a little expensive, and I'm sure there's a better way.
    // However, the "choose the next smallest distance" problem feels easier in my head.
    //
    // So, we're going to do this.

    autofreearr Distance *dist = NULL;

    for (i32 i = 0; i < arrlen(boxes); i++) {
        for (i32 j = 0; j < arrlen(boxes); j++) {
            if (i == j) continue;
            u32 box_distance = ComputeDistanceBetween(&boxes[i], &boxes[j]);
            Distance d = {
                .p1 = i,
                .p2 = j,
                .distance = box_distance
            };
            arrput(dist, d);
        }
    }

    qsort(dist, arrlen(dist), sizeof(*dist), comp_distance);
    assert(arrlen(dist) >= P1_CONNECTION_COUNT);

    i32 connections_made = 0;

    for (i32 i = 0; connections_made < P1_CONNECTION_COUNT; i++) {
        assert(i < arrlen(dist));

        Distance *z = &dist[i];

        SetVisited(boxes, false);
        if (IsInNetwork(boxes + z->p1, boxes + z->p2)) {
            continue;
        }

        printf("connecting %d and %d\n", z->p1, z->p2);

        arrput(boxes[z->p1].connections, boxes + z->p2);
        arrput(boxes[z->p2].connections, boxes + z->p1);

        connections_made++;
    }

    i32 curr = -1;
    autofreearr i32 *sizes = NULL;

    SetVisited(boxes, false);
    while ((curr = FindUnvisitedBox(boxes)) >= 0) {
        i32 graph_length = CountBoxesInCircuit(boxes + curr);
        printf("unvisited box %d - length %d\n", curr, graph_length);
        arrput(sizes, graph_length);
    }

    qsort(sizes, arrlen(sizes), sizeof(*sizes), comp_i32);
    ans = sizes[0] * sizes[1] * sizes[2];

    printf("p1: %ld\n", ans);
}

void p2()
{
    i64 ans = 0;
	autofreelines char **lines = read_all_lines();

	for (i32 i = 0; i < arrlen(lines); i++) {
	}

    printf("p2: %ld\n", ans);
}

int main(int argc, char **argv)
{
    p1();
    rewind(stdin);
    p2();
    return 0;
}

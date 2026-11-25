#include "common.h"

#define X 0
#define Y 1
#define Z 2

typedef struct JunctionConnection {
    i64 distance;
    i64 from;
    i64 to;
    i32 enabled;
    i32 traversed;
} JunctionConnection;

typedef struct JunctionBox {
    i64 arr[3];
} JunctionBox;

i64 SQ(i64 v)
{
    return v * v;
}

i64 ComputeStraightLineDistance(i64 x1, i64 y1, i64 z1, i64 x2, i64 y2, i64 z2)
{
    return (i64)sqrt(SQ(x1 - x2) + SQ(y1 - y2) + SQ(z1 - z2));
}

int comp_junction_connection(const void *a, const void *b)
{
    JunctionConnection *ca = (JunctionConnection *)a;
    JunctionConnection *cb = (JunctionConnection *)b;
    if (ca->distance > cb->distance)
        return 1;
    if (ca->distance < cb->distance)
        return -1;
    return 0;
}

void ComputeDistances(JunctionBox *junction_boxes, JunctionConnection **connections)
{
    for (i32 i = 0; i < arrlen(junction_boxes); i++) {
        for (i32 j = i + 1; j < arrlen(junction_boxes); j++) { // ?? does this prevent us from
                                                               // having too many things?
            i64 dist = ComputeStraightLineDistance(
                junction_boxes[i].arr[X],
                junction_boxes[i].arr[Y],
                junction_boxes[i].arr[Z],
                junction_boxes[j].arr[X],
                junction_boxes[j].arr[Y],
                junction_boxes[j].arr[Z]
            );

            JunctionConnection conn = {
                .distance = dist,
                .from = i,
                .to = j,
                .traversed = false
            };

            arrput(*connections, conn);
        }
    }

    qsort((*connections), arrlen(*connections), sizeof(**connections), comp_junction_connection);
}

void ConnectAToB(Connection *connections, i64 from, i64 to)
{
    for (i32 i = 0; i < arrlen(connections); i++) {
        if (connections[i].from == from && connections[i].to == to) {
            connections[i].traversed = true;
        }
        if (connections[i].to == from && connections[i].from == to) {
            connections[i].traversed = true;
        }
    }
}

bool IsConnected(Connection *connections, i64 from, i64 to)
{
    for (i32 i = 0; i < arrlen(connections); i++) {
        if (connections[i].from == from && connections[i].to == to) {
            return connections[i].enabled;
        }
        if (connections[i].to == from && connections[i].from == to) {
            connections[i].enabled = true;
        }
    }
}

bool IsInGraphRecurse(Connection *connections, i64 haystack, i64 needle)
{
    connections[haystack].traversed = true;
    if (connections[haystack].from == needle || connections[haystack].to == needle) {
        return true;
    }
}

bool IsInGraph(Connection *connections, i64 haystack, i64 needle)
{
    for (i32 i = 0; i < arrlen(connections); i++) {
        connections[i].traversed = false;
    }
    return IsInGraphRecurse(connections, haystack, needle);
}

void p1()
{
    i64 ans = 0;
	autofreelines char **lines = read_all_lines();
    autofreearr JunctionBox *junction_boxes = NULL;
    autofreearr JunctionConnection *connections = NULL;

	for (i32 i = 0; i < arrlen(lines); i++) {
        i64 p[3];
        u32 j = 0;
        for (char *s = strtok(lines[i], ","); s; s = strtok(NULL, ",")) {
            p[j++] = atoi(s);
        }
        JunctionBox curr = {
            .arr[0] = p[0],
            .arr[1] = p[1],
            .arr[2] = p[2],
        };
        arrput(junction_boxes, curr);
	}

    ComputeDistances(junction_boxes, &connections);

    for (i32 i = 0; i < arrlen(connections); i++) {
        if (!connections[i].enabled && IsInGraph(connections, connections[i].from, connections[i].to)) {
            ConnectAToB(connections, connections[i].from, connections[i].to);
        }

        printf("%ld - Connect %ld to %ld\n  %ld, %ld, %ld -> %ld, %ld, %ld\n",
            connections[i].distance, connections[i].from, connections[i].to,
            junction_boxes[connections[i].from].arr[X],
            junction_boxes[connections[i].from].arr[Y],
            junction_boxes[connections[i].from].arr[Z],
            junction_boxes[connections[i].to  ].arr[X],
            junction_boxes[connections[i].to  ].arr[Y],
            junction_boxes[connections[i].to  ].arr[Z]
        );
    }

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

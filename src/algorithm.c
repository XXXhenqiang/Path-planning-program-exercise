#include "graph.h"
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

// 全局数组记录路径（用于 DFSAllPaths ）
int path[MAXV];
bool visited[MAXV];
int pathIndex = 0;

// 全局变量用于 TSP 算法
static int bestRoute[MAXV];
static int currentRoute[MAXV];
static bool tspVisited[MAXV];
static int minDistGlobal = INF;

//深度优先搜索找所有路径
void DFSAllPaths(MatGraph g, int start, int end) {
    visited[start] = true;
    path[pathIndex++] = start;

    if (start == end) {
        printf("路径: ");
        for (int i = 0; i < pathIndex; i++) {
            printf("%s", g.vexs[path[i]].name);
            if (i != pathIndex - 1) printf(" -> ");
        }
        printf("\n");
    } else {
        for (int i = 0; i < g.n; i++) {
            if (g.edges[start][i] != INF && !visited[i] && g.vexs[i].status == 0) {
                DFSAllPaths(g, i, end);
            }
        }
    }

    visited[start] = false;
    pathIndex--;
}

// 封装函数供外部调用找所有路径
void FindAllPaths(MatGraph g, int start, int end) {
    if (start < 0 || start >= g.n || end < 0 || end >= g.n) {
        printf("景点编号无效！\n");
        return;
    }

    if (g.vexs[start].status != 0 || g.vexs[end].status != 0) {
        printf("景点已被标记为无效！\n");
        return;
    }

    for (int i = 0; i < g.n; i++) {
        visited[i] = false;
        path[i] = -1;
    }
    pathIndex = 0;

    printf("从 %s 到 %s 的所有路径：\n", g.vexs[start].name, g.vexs[end].name);
    DFSAllPaths(g, start, end);
}

// Floyd算法实现
void Floyd(MatGraph g, int A_floyd[MAXV][MAXV], int path_floyd[MAXV][MAXV]) {
    for (int i = 0; i < g.n; i++) {
        for (int j = 0; j < g.n; j++) {
            A_floyd[i][j] = g.edges[i][j];
            path_floyd[i][j] = (A_floyd[i][j] != INF && A_floyd[i][j] != 0) ? i : -1;
        }
    }

    for (int k = 0; k < g.n; k++) {
        if (g.vexs[k].status != 0) continue;

        for (int i = 0; i < g.n; i++) {
            if (g.vexs[i].status != 0) continue;

            for (int j = 0; j < g.n; j++) {
                if (g.vexs[j].status != 0) continue;

                if (A_floyd[i][k] != INF && A_floyd[k][j] != INF && A_floyd[i][k] + A_floyd[k][j] < A_floyd[i][j]) {
                    A_floyd[i][j] = A_floyd[i][k] + A_floyd[k][j];
                    path_floyd[i][j] = path_floyd[k][j];
                }
            }
        }
    }
}

// 打印从起点到终点的最短路径
void PrintPath(MatGraph g, int A_floyd[MAXV][MAXV], int path_floyd[MAXV][MAXV], int start, int end) {
    if (start < 0 || start >= g.n || end < 0 || end >= g.n) {
        printf("景点编号无效！\n");
        return;
    }

    if (g.vexs[start].status != 0 || g.vexs[end].status != 0) {
        printf("景点已被标记为无效！\n");
        return;
    }

    if (A_floyd[start][end] == INF) {
        printf("从 %s 到 %s 没有路径！\n", g.vexs[start].name, g.vexs[end].name);
        return;
    }

    printf("从 %s 到 %s 的最短路径：\n", g.vexs[start].name, g.vexs[end].name);

    int stack[MAXV], top = -1;
    int curr = end;

    while (curr != start) {
        stack[++top] = curr;
        curr = path_floyd[start][curr];
    }

    stack[++top] = start;

    printf("路径: ");
    for (int i = top; i > 0; i--) {
        printf("%s -> ", g.vexs[stack[i]].name);
    }
    printf("%s\n", g.vexs[stack[0]].name);

    printf("距离: %d\n", A_floyd[start][end]);
}

// 辅助：回溯法求解TSP（基于数组索引操作 ）
static void backtrack(int depth, int currentIdx, int cost, MatGraph g,
                      int A_floyd[MAXV][MAXV], int verticesIdx[], int totalVertices) {
    if (depth == totalVertices - 1) {
        int startIdx = verticesIdx[0];
        if (A_floyd[currentIdx][startIdx] != INF) {
            int totalCost = cost + A_floyd[currentIdx][startIdx];
            if (totalCost < minDistGlobal) {
                minDistGlobal = totalCost;
                for (int i = 0; i < totalVertices; i++) {
                    bestRoute[i] = verticesIdx[i];
                }
                bestRoute[totalVertices] = startIdx;
            }
        }
        return;
    }

    for (int i = 1; i < totalVertices; i++) {
        if (!tspVisited[i] && A_floyd[currentIdx][verticesIdx[i]] != INF) {
            tspVisited[i] = true;
            currentRoute[depth + 1] = g.vexs[verticesIdx[i]].no;
            backtrack(depth + 1, verticesIdx[i], cost + A_floyd[currentIdx][verticesIdx[i]],
                      g, A_floyd, verticesIdx, totalVertices);
            tspVisited[i] = false;
        }
    }
}

// TSP算法求解多景点最佳路径
void tsp(MatGraph g, int startNo, int mustVisitNo[], int mustVisitCount, int route[], int *minDist) {
    int startIdx = FindAttractionByNo(g, startNo);
    if (startIdx == -1 || g.vexs[startIdx].status != 0) {
        printf("起点无效！\n");
        *minDist = INF;
        return;
    }

    int mustVisitIdx[MAXV];
    for (int i = 0; i < mustVisitCount; i++) {
        int idx = FindAttractionByNo(g, mustVisitNo[i]);
        if (idx == -1 || g.vexs[idx].status != 0) {
            printf("必访景点 %d 无效！\n", mustVisitNo[i]);
            *minDist = INF;
            return;
        }
        mustVisitIdx[i] = idx;
    }

    if (mustVisitCount == 0) {
        route[0] = startNo;
        *minDist = 0;
        return;
    }

    int A_floyd[MAXV][MAXV], path_floyd[MAXV][MAXV];
    Floyd(g, A_floyd, path_floyd);

    int *verticesIdx = (int *)malloc((mustVisitCount + 1) * sizeof(int));
    if (verticesIdx == NULL) {
        printf("内存分配失败！\n");
        *minDist = INF;
        return;
    }
    verticesIdx[0] = startIdx;
    for (int i = 0; i < mustVisitCount; i++) {
        verticesIdx[i + 1] = mustVisitIdx[i];
    }
    int totalVertices = mustVisitCount + 1;

    minDistGlobal = INF;
    currentRoute[0] = startNo;
    for (int i = 0; i < totalVertices; i++) {
        tspVisited[i] = false;
    }

    backtrack(0, startIdx, 0, g, A_floyd, verticesIdx, totalVertices);

    if (minDistGlobal != INF) {
        *minDist = minDistGlobal;
        for (int i = 0; i <= totalVertices; i++) {
            route[i] = g.vexs[bestRoute[i]].no;
        }
    } else {
        *minDist = INF;
    }

    free(verticesIdx);
}

// 打印TSP路径
void printTSPPath(MatGraph g, int route[], int length, int distance) {
    if (distance == INF) {
        printf("没有找到可行的路径！\n");
        return;
    }

    printf("最佳访问路径（总距离: %d）:\n", distance);
    for (int i = 0; i < length; i++) {
        printf("%d. %s", i + 1, g.vexs[route[i]].name);
        if (i < length - 1) {
            printf(" -> ");
        }
    }
    printf("\n");
}
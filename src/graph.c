// graph.c
#include "graph.h"
#include <stdio.h>
#include <string.h>

// 创建图的邻接矩阵
void CreateMat(MatGraph *g, int A[MAXV][MAXV], int n, int e, VertexType vexs[]) {
    g->n = n;
    g->e = e;

    // 复制顶点信息
    for (int i = 0; i < n; i++) {
        g->vexs[i] = vexs[i];
    }

    // 初始化邻接矩阵
    for (int i = 0; i < MAXV; i++) {
        for (int j = 0; j < MAXV; j++) {
            if (i < n && j < n) {
                g->edges[i][j] = A[i][j];
            } else {
                g->edges[i][j] = INF;
            }
        }
    }
}

// 增加道路（边）
bool AddEdge(MatGraph *g, int v1, int v2, int weight) {
    if (g == NULL) {
        printf("错误：图未初始化（指针为空）！\n");
        return false;
    }

    // 检查顶点是否有效
    if (v1 < 0 || v1 >= MAXV || v2 < 0 || v2 >= MAXV) {
        printf("错误：顶点编号无效！\n");
        return false;
    }

    if (g->vexs[v1].status != 0 || g->vexs[v2].status != 0) {
        printf("错误：顶点无效！\n");
        return false;
    }

    // 添加边
    if (g->edges[v1][v2] == INF) {
        g->e++; // 只有当边不存在时才增加边数
    }
    g->edges[v1][v2] = weight;

    printf("成功添加边：从 %s 到 %s，权重 %d\n",
           g->vexs[v1].name, g->vexs[v2].name, weight);
    return true;
}

// 删除道路（边）
bool DeleteEdge(MatGraph *g, int v1, int v2) {
    if (g == NULL) {
        printf("错误：图未初始化（指针为空）！\n");
        return false;
    }

    // 检查顶点是否有效
    if (v1 < 0 || v1 >= MAXV || v2 < 0 || v2 >= MAXV) {
        printf("错误：顶点编号无效！\n");
        return false;
    }

    // 检查边是否存在
    if (g->edges[v1][v2] == INF) {
        printf("错误：边不存在！\n");
        return false;
    }

    // 删除边
    g->edges[v1][v2] = INF;
    g->e--;

    printf("成功删除边：从 %s 到 %s\n",
           g->vexs[v1].name, g->vexs[v2].name);
    return true;
}

// 查询景点信息
void QueryVertex(MatGraph g, int no) {
    int idx = FindAttractionByNo(g, no);

    if (idx == -1) {
        printf("景点编号无效！\n");
        return;
    }

    printf("景点信息：\n");
    printf("  编号：%d\n", g.vexs[idx].no);
    printf("  名称：%s\n", g.vexs[idx].name);
    printf("  简介：%s\n", g.vexs[idx].info);
    printf("  坐标：(%d, %d)\n", g.vexs[idx].x, g.vexs[idx].y);
}

// 获取景点坐标
void GetAttractionPosition(MatGraph g, int no, int *x, int *y) {
    int idx = FindAttractionByNo(g, no);

    if (idx == -1) {
        *x = *y = -1; // 未找到景点
    } else {
        *x = g.vexs[idx].x;
        *y = g.vexs[idx].y;
    }
}
// attraction.c
#include "graph.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>

// 初始化景点信息
void InitAttractions(MatGraph *g) {
    for (int i = 0; i < MAXV; i++) {
        g->vexs[i].status = 1; // 1表示无效，0表示有效
        g->vexs[i].no = -1;
        g->vexs[i].name[0] = '\0';
        g->vexs[i].info[0] = '\0';
    }
    g->n = 0; // 有效景点数初始化为0
    g->e = 0; // 边数初始化为0

    // 初始化邻接矩阵为无穷大
    for (int i = 0; i < MAXV; i++) {
        for (int j = 0; j < MAXV; j++) {
            g->edges[i][j] = INF;
        }
        g->edges[i][i] = 0; // 自己到自己的距离为0
    }
}

// 按编号查找景点（返回索引，-1表示未找到）
int FindAttractionByNo(MatGraph g, int no) {
    for (int i = 0; i < MAXV; i++) {
        if (g.vexs[i].status == 0 && g.vexs[i].no == no) {
            return i;
        }
    }
    return -1;
}

// 新增景点
bool AddVertex(MatGraph *g, VertexType newVex) {
    // 防御性检查：图指针为空
    if (g == NULL) {
        printf("错误：图未初始化（指针为空）！\n");
        return false;
    }

    // 检查景点数量是否达上限
    if (g->n >= MAXV) {
        printf("错误：景点数量已达上限（MAXV=%d），无法新增！\n", MAXV);
        return false;
    }

    // 检查编号是否已存在（有效景点中）
    if (FindAttractionByNo(*g, newVex.no) != -1) {
        printf("错误：编号 %d 已存在，新增失败！\n", newVex.no);
        return false;
    }

    // 找第一个无效位置存新景点
    for (int i = 0; i < MAXV; i++) {
        if (g->vexs[i].status == 1) {  // 1 表示无效
            g->vexs[i] = newVex;
            g->vexs[i].status = 0;     // 标记为有效
            g->n++;                     // 有效景点数+1
            printf("成功新增景点：编号 %d\n", newVex.no);
            return true;
        }
    }

    printf("错误：内部错误，无法找到空位新增景点！\n");
    return false;
}

// 删除景点（按编号）
bool DeleteVertex(MatGraph *g, int no) {
    if (g == NULL) return false;

    int idx = FindAttractionByNo(*g, no);
    if (idx == -1) {
        printf("错误：未找到编号 %d 的有效景点，删除失败！\n", no);
        return false;
    }

    // 标记景点为无效
    g->vexs[idx].status = 1;
    g->n--;

    // 清除相关的边
    for (int i = 0; i < MAXV; i++) {
        if (g->edges[idx][i] != INF) {
            g->edges[idx][i] = INF;
            g->e--;
        }
        if (g->edges[i][idx] != INF) {
            g->edges[i][idx] = INF;
            g->e--;
        }
    }

    printf("成功删除景点：编号 %d\n", no);
    return true;
}

// 修改景点信息
bool UpdateVertex(MatGraph *g, int no, VertexType newVex) {
    if (g == NULL) return false;

    int idx = FindAttractionByNo(*g, no);
    if (idx == -1) {
        printf("错误：未找到编号 %d 的有效景点，更新失败！\n", no);
        return false;
    }

    // 更新景点信息（保留原编号）
    strncpy(g->vexs[idx].name, newVex.name, sizeof(g->vexs[idx].name) - 1);
    strncpy(g->vexs[idx].info, newVex.info, sizeof(g->vexs[idx].info) - 1);
    g->vexs[idx].x = newVex.x;
    g->vexs[idx].y = newVex.y;

    printf("成功更新景点：编号 %d，名称 %s\n", no, g->vexs[idx].name);
    return true;
}
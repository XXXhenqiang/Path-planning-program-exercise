// graph.h
#ifndef GRAPH_H
#define GRAPH_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <math.h>

#define MAXV 100   // 顶点最大数量
#define INF 0x3f3f3f3f // 无穷大（整数）

// 景点顶点结构体
typedef struct {
    int no;        // 编号
    char name[50]; // 名称
    char info[200];// 简介
    int status;    // 0有效，1无效
    int x, y;      // 图形界面中的坐标位置
} VertexType;

// 邻接矩阵图结构体
typedef struct {
    VertexType vexs[MAXV]; // 顶点数组
    int edges[MAXV][MAXV]; // 邻接矩阵
    int n, e;              // 顶点数、边数
} MatGraph;

// 函数声明
void InitAttractions(MatGraph *g);
void CreateMat(MatGraph *g, int A[MAXV][MAXV], int n, int e, VertexType vexs[]);
void QueryVertex(MatGraph g, int no);
void Floyd(MatGraph g, int A_floyd[MAXV][MAXV], int path_floyd[MAXV][MAXV]);
void PrintPath(MatGraph g, int A_floyd[MAXV][MAXV], int path_floyd[MAXV][MAXV], int start, int end);
void FindAllPaths(MatGraph g, int start, int end);
bool AddEdge(MatGraph *g, int v1, int v2, int weight);
bool DeleteEdge(MatGraph *g, int v1, int v2);
bool AddVertex(MatGraph *g, VertexType newVex);
bool DeleteVertex(MatGraph *g, int no);
bool UpdateVertex(MatGraph *g, int no, VertexType newVex);
int FindAttractionByNo(MatGraph g, int no);
// TSP 相关函数
void tsp(MatGraph g, int start, int mustVisit[], int mustVisitCount, int route[], int *minDist);
void printTSPPath(MatGraph g, int route[], int length, int distance);

// 获取景点坐标
void GetAttractionPosition(MatGraph g, int no, int *x, int *y);


#endif // GRAPH_H
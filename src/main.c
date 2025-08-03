// main.c
#include "graph.h"
#include <stdio.h>
#include <windows.h>
#include <string.h>
#include <stdlib.h>

void printMenu() {
    printf("\n=== 欢迎来到海南大学校园导游盲盒系统===\n");
    printf(" 1. 按心意选择一个景点（1~10）\n");
    printf(" 2. 查询两景点最短路径\n");
    printf(" 3. 查询两景点所有路径\n");
    printf(" 4. 新增景点\n");
    printf(" 5. 新增道路\n");
    printf(" 6. 删除景点\n");
    printf(" 7. 删除道路\n");
    printf(" 8. 多景点最佳路径规划\n");
    printf(" 0. 退出系统\n");
    printf("海纳百川，大道致远\n");
    printf("请输入操作编号：");

}

int main() {
#if defined(_WIN32) || defined(_WIN64)
    SetConsoleOutputCP(65001); // 设置控制台UTF-8编码，支持中文显示
#endif
    MatGraph g;
    InitAttractions(&g);

    // 初始化邻接矩阵
    int A[MAXV][MAXV] = {
        {0, INF, INF, INF, INF, 264, 659, INF, INF, 977},
        {INF, 0, 1300, INF, INF, INF, 317, 685, INF, INF},
        {INF, 1300, 0, 320, INF, INF, 1100, INF, INF, INF},
        {INF, INF, 320, 0, INF, 666, INF, INF, 507, INF},
        {INF, INF, INF, INF, 0, 275, INF, INF, INF, INF},
        {264, INF, INF, 666, 275, 0, INF, INF, 182, INF},
        {659, 317, 1100, INF, INF, 190, 0, INF, 599, 554},
        {INF, 685, INF, INF, INF, INF, INF, 0, INF, 703},
        {INF, INF, INF, 507, INF, 182, 599, INF, 0, INF},
        {977, INF, INF, INF, INF, INF, 554, 703, INF, 0}
    };
    int n = 10; // 景点数量
    int e = 15; // 边数

    // 初始化景点信息
    VertexType vexs[10] = {
        {0, "协同创新中心", "国际化协同创新发展平台", 0, -200, -100},
        {1, "南洋文化馆", "海南大学新建筑，地标建筑", 0, 0, -100},
        {2, "新南门", "学校大门，面朝大海", 0, -200, 100},
        {3, "体育馆", "海南大学重要的体育活动中心", 0, -100, 100},
        {4, "国家重点实验室", "聚焦南海海洋资源利用", 0, 100, 100},
        {5, "校史馆", "珍藏海南大学发展脉络的时光宝库", 0, -100, 0},
        {6, "网络空间安全学院", "网络空间安全学院（密码学院）所在地", 0, 0, 0},
        {7, "东坡湖", "波光潋滟，郁郁葱葱", 0, 100, -100},
        {8, "第三教学楼", "主教学楼之一，含文化佳景观", 0, 0, 50},
        {9, "图书馆", "学校主图书馆，馆藏丰富，学习自习区", 0, 100, 0}
    };

    // 创建图
    CreateMat(&g, A, n, e, vexs);

    int choice = -1;
    while (choice != 0) {
        printMenu();
        scanf("%d", &choice);
        getchar(); // 吸收换行符，避免影响后续输入

        switch (choice) {
            case 1: { // 查询景点信息（按编号）
                int no;
                printf("请输入景点编号：");
                scanf("%d", &no);
                QueryVertex(g, no);
                break;
            }

            case 2: { // 查询两景点最短路径
                int start, end;
                printf("请输入起点编号：");
                scanf("%d", &start);
                printf("请输入终点编号：");
                scanf("%d", &end);

                int A_floyd[MAXV][MAXV], path_floyd[MAXV][MAXV];
                Floyd(g, A_floyd, path_floyd);
                PrintPath(g, A_floyd, path_floyd, start, end);
                break;
            }

            case 3: { // 查询两景点所有路径
                int start, end;
                printf("请输入起点编号：");
                scanf("%d", &start);
                printf("请输入终点编号：");
                scanf("%d", &end);
                FindAllPaths(g, start, end);
                break;
            }

            case 4: { // 新增景点
                VertexType newV;
                printf("请输入新景点编号：");
                scanf("%d", &newV.no);
                printf("请输入新景点名称：");
                scanf("%s", newV.name);
                printf("请输入新景点简介：");
                scanf(" %[^\n]s", newV.info); // 读取包含空格的字符串
                printf("请输入新景点坐标(x y)：");
                scanf("%d %d", &newV.x, &newV.y);
                newV.status = 0; // 标记为有效

                if (AddVertex(&g, newV)) {
                    printf("新增景点成功！\n");
                } else {
                    printf("新增景点失败！\n");
                }
                break;
            }

            case 5: { // 新增道路
                int v1, v2, weight;
                printf("请输入道路起点编号：");
                scanf("%d", &v1);
                printf("请输入道路终点编号：");
                scanf("%d", &v2);
                printf("请输入道路权重（距离）：");
                scanf("%d", &weight);

                if (AddEdge(&g, v1, v2, weight)) {
                    printf("新增道路成功！\n");
                } else {
                    printf("新增道路失败！\n");
                }
                break;
            }

            case 6: { // 删除景点
                int no;
                printf("请输入要删除的景点编号：");
                scanf("%d", &no);

                if (DeleteVertex(&g, no)) {
                    printf("删除景点成功！\n");
                } else {
                    printf("删除景点失败！\n");
                }
                break;
            }

            case 7: { // 删除道路
                int v1, v2;
                printf("请输入要删除的道路起点编号：");
                scanf("%d", &v1);
                printf("请输入要删除的道路终点编号：");
                scanf("%d", &v2);

                if (DeleteEdge(&g, v1, v2)) {
                    printf("删除道路成功！\n");
                } else {
                    printf("删除道路失败！\n");
                }
                break;
            }

            case 8: { // 多景点最佳路径规划
                int start, mustVisitCount;
                int mustVisit[MAXV];

                printf("请输入起点编号: ");
                scanf("%d", &start);
                printf("请输入需要访问的景点数量：");
                scanf("%d", &mustVisitCount);

                if (mustVisitCount > 8) {
                    printf("当前仅支持对8个景点数量内进行查询！\n");
                    break;
                }

                printf("请依次输入需要访问的景点编号（不含起点）：\n");
                for (int i = 0; i < mustVisitCount; i++) {
                    printf("景点%d: ", i + 1);
                    scanf("%d", &mustVisit[i]);
                }

                // 求解TSP
                int route[MAXV];
                int minDist;
                tsp(g, start, mustVisit, mustVisitCount, route, &minDist);

                printTSPPath(g, route, mustVisitCount + 1, minDist);
                break;
            }

            case 0: { // 退出系统
                printf("生活因热爱而滚烫！海大欢迎您\n");
                break;
            }

            default: {
                printf("无效操作，请输入 0-8 之间的编号！\n");
                break;
            }
        }
    }

    return 0;
}
#include <iostream>
#include <vector>
#include <queue>
#include <limits>
#include <unordered_map>
#include <algorithm>
#include <string>

/*
g++ - std = c++17 main.cpp - o graph
. / graph
*/

using namespace std;

// ====================== 边结构体定义 ======================
// 表示图中无向边的结构体（因无向图，边的两个节点地位平等）
struct Edge {
    int to;         // 边的目标节点编号
    int weight;     // 边的权重（长度/代价）
    // 构造函数：初始化边的目标节点和权重
    Edge(int t, int w) : to(t), weight(w) {}
};

// ====================== 并查集(DSU) - 用于Kruskal算法 ===================
// 并查集（Disjoint Set Union）：解决动态连通性问题，核心是查找(find)和合并(unite)
class DSU {
private:
    vector<int> parent;  // 父节点数组：parent[i]表示i的父节点
    vector<int> rankv;   // 秩数组：用于按秩合并，优化合并效率

public:
    // 构造函数：初始化并查集
    // n: 节点总数
    DSU(int n) : parent(n), rankv(n, 0) {
        // 初始时每个节点的父节点是自身（自成一个集合）
        for (int i = 0; i < n; i++) parent[i] = i;
    }

    // 查找节点x的根节点（带路径压缩优化）
    // 路径压缩：将查找路径上的所有节点直接指向根节点，降低后续查找复杂度
    int find(int x) {
        if (parent[x] != x)
            parent[x] = find(parent[x]);  // 递归查找根节点并压缩路径
        return parent[x];
    }

    // 合并两个节点x和y所在的集合（按秩合并优化）
    // 按秩合并：将秩小的集合合并到秩大的集合下，保持树的高度尽可能小
    void unite(int x, int y) {
        x = find(x);  // 先找到x的根节点
        y = find(y);  // 先找到y的根节点
        if (x == y) return;  // 若已在同一集合，无需合并

        // 按秩合并逻辑
        if (rankv[x] < rankv[y]) parent[x] = y;  // x的秩更小，合并到y
        else if (rankv[x] > rankv[y]) parent[y] = x;  // y的秩更小，合并到x
        else {
            parent[y] = x;       // 秩相等时，将y合并到x
            rankv[x]++;          // x的秩加1
        }
    }
};

// ====================== 图类定义 ======================
// 无向加权图的邻接表实现
class Graph {
private:
    int n;                      // 图的节点总数
    vector<vector<Edge>> adj;   // 邻接表：adj[u]存储节点u的所有出边

public:
    // 构造函数：初始化节点数为nodes的空图
    Graph(int nodes) : n(nodes), adj(nodes) {}

    // 添加无向边：u和v之间添加权重为w的边
    // 无向边需在两个节点的邻接表中各添加一次
    void addEdge(int u, int v, int w) {
        adj[u].emplace_back(v, w);  // u的邻接表添加指向v的边
        adj[v].emplace_back(u, w);  // v的邻接表添加指向u的边
    }

    // 获取节点u的所有邻接边（只读）
    const vector<Edge>& getNeighbors(int u) const {
        return adj[u];
    }

    // 获取图的节点总数
    int size() const {
        return n;
    }
};

// ====================== Dijkstra最短路径算法 ======================
// 功能：计算从start节点到所有其他节点的最短路径
// 参数：
//   g: 输入的图（const引用避免拷贝）
//   start: 起始节点编号
//   log_seq: 输出参数，记录算法执行过程中访问节点的顺序和当前最短距离（用于可视化）
// 返回值：vector<int>，dist[i]表示start到i的最短路径长度
vector<int> dijkstra(const Graph& g, int start, vector<pair<int, int>>& log_seq) {
    int n = g.size();  // 获取图的节点总数
    // 初始化距离数组：dist[i]表示start到i的最短距离，初始为无穷大
    vector<int> dist(n, numeric_limits<int>::max());
    dist[start] = 0;   // 起始节点到自身的距离为0

    // 优先队列（最小堆）：存储(当前最短距离, 节点编号)，按距离升序排列
    // 用于每次选择当前距离最小的节点进行松弛操作
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
    pq.push({ 0, start });  // 起始节点入队

    while (!pq.empty()) {
        // 取出当前距离最小的节点（C++17结构化绑定）
        auto [d, u] = pq.top();
        pq.pop();

        // 跳过旧数据：若当前队列中的距离大于已记录的最短距离，说明是过时数据，无需处理
        if (d > dist[u]) continue;

        // 记录访问日志：用于后续可视化展示算法执行过程
        log_seq.push_back({ u, d });

        // 对节点u的所有邻接边进行松弛操作
        for (auto& e : g.getNeighbors(u)) {
            int v = e.to;    // 邻接节点
            int w = e.weight; // 边权重
            // 松弛条件：若经过u到v的路径比当前记录的更短，则更新
            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;          // 更新最短距离
                pq.push({ dist[v], v });        // 新的距离和节点入队
            }
        }
    }
    return dist;  // 返回所有节点的最短距离数组
}

// ====================== Prim最小生成树算法 ======================
// 功能：从start节点开始构建图的最小生成树（MST）
// 参数：
//   g: 输入的图
//   start: 起始节点编号
// 返回值：vector<pair<int, int>>，存储MST的所有边（u, v）
vector<pair<int, int>> prim(const Graph& g, int start) {
    int n = g.size();                  // 节点总数
    vector<bool> visited(n, false);    // 标记节点是否已加入MST
    vector<pair<int, int>> mst;        // 存储MST的边

    // 优先队列（最小堆）：存储(边权重, 源节点, 目标节点)，按权重升序排列
    // 用于选择连接MST和非MST节点的最小权重边
    priority_queue<tuple<int, int, int>, vector<tuple<int, int, int>>, greater<>> pq;
    pq.push({ 0, -1, start });  // 起始节点入队（源节点-1表示无父节点）

    while (!pq.empty()) {
        // 取出权重最小的边（C++17结构化绑定）
        auto [w, from, to] = pq.top();
        pq.pop();

        // 若目标节点已加入MST，跳过
        if (visited[to]) continue;
        visited[to] = true;  // 将目标节点加入MST

        // 若不是起始节点，将这条边加入MST（起始节点无父节点）
        if (from != -1) mst.push_back({ from, to });

        // 遍历当前节点的所有邻接边，将未加入MST的节点对应的边入队
        for (auto& e : g.getNeighbors(to)) {
            if (!visited[e.to]) {
                pq.push({ e.weight, to, e.to });
            }
        }
    }

    return mst;  // 返回MST的边集合
}

// ====================== Kruskal最小生成树算法 ======================
// 功能：基于并查集构建图的最小生成树（MST）
// 参数：g: 输入的图
// 返回值：vector<pair<int, int>>，存储MST的所有边（u, v）
vector<pair<int, int>> kruskal(const Graph& g) {
    int n = g.size();  // 节点总数
    DSU dsu(n);        // 初始化并查集，用于检测环
    vector<tuple<int, int, int>> edges;  // 存储所有边：(权重, 节点u, 节点v)

    // 遍历邻接表，收集所有无向边（避免重复：只收集u < v的边）
    for (int u = 0; u < n; u++) {
        for (auto& e : g.getNeighbors(u)) {
            if (u < e.to) edges.push_back({ e.weight, u, e.to });
        }
    }

    // 按边权重升序排序（核心：每次选权重最小的边）
    sort(edges.begin(), edges.end());

    vector<pair<int, int>> mst;  // 存储MST的边
    // 遍历排序后的边，依次尝试加入MST（无环则加入）
    for (auto& [w, u, v] : edges) {
        // 若u和v不在同一集合（加入该边不会形成环）
        if (dsu.find(u) != dsu.find(v)) {
            dsu.unite(u, v);               // 合并两个集合
            mst.push_back({ u, v });       // 将边加入MST
        }
    }
    return mst;  // 返回MST的边集合
}

// ====================== 可视化日志输出（JSON格式） ======================
// 功能：将Dijkstra算法的访问日志输出为JSON格式，便于前端可视化展示
// 参数：log_seq: Dijkstra算法记录的(节点, 距离)序列
void printJsonLog(const vector<pair<int, int>>& log_seq) {
    cout << "{\n  \"visited\": [\n";
    for (size_t i = 0; i < log_seq.size(); i++) {
        cout << "    {\"node\": " << log_seq[i].first
            << ", \"dist\": " << log_seq[i].second << "}";
        // 最后一个元素后不加逗号，符合JSON格式规范
        if (i + 1 != log_seq.size()) cout << ",";
        cout << "\n";
    }
    cout << "  ]\n}\n";
}

// ====================== 主函数：测试算法 ======================
int main() {
    // 1. 构建示例图（6个节点的无向加权图）
    Graph g(6);
    // 添加边：(u, v, weight)
    g.addEdge(0, 1, 4);
    g.addEdge(0, 2, 2);
    g.addEdge(1, 2, 5);
    g.addEdge(1, 3, 10);
    g.addEdge(2, 4, 3);
    g.addEdge(4, 3, 4);
    g.addEdge(3, 5, 11);

    // 2. 执行Dijkstra算法（从节点0出发）
    vector<pair<int, int>> log_seq;  // 存储Dijkstra访问日志
    auto dist = dijkstra(g, 0, log_seq);

    // 输出Dijkstra结果：各节点到0的最短距离
    cout << "Dijkstra算法（起始节点0）结果：\n";
    for (int i = 0; i < dist.size(); i++) {
        cout << "节点 " << i << " : 最短距离 = " << dist[i] << "\n";
    }

    // 输出Dijkstra访问日志（JSON格式）
    cout << "\nDijkstra算法执行日志（JSON格式）：\n";
    printJsonLog(log_seq);

    // 3. 执行Prim算法构建MST（从节点0出发）
    cout << "\nPrim算法生成的最小生成树边：\n";
    for (auto& p : prim(g, 0)) {
        cout << p.first << " - " << p.second << "\n";
    }

    // 4. 执行Kruskal算法构建MST
    cout << "\nKruskal算法生成的最小生成树边：\n";
    for (auto& p : kruskal(g)) {
        cout << p.first << " - " << p.second << "\n";
    }

    return 0;
}
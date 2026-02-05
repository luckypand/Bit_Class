#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <queue>
#include <stack>
#include <unordered_map>

using namespace std;

// 二叉树节点定义
struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
    TreeNode(int x, TreeNode* l, TreeNode* r) : val(x), left(l), right(r) {}
};

// 图格式的JSON构建器
class GraphJsonBuilder {
private:
    int nodeIdCounter = 1;
    unordered_map<TreeNode*, string> nodeIdMap;
    vector<string> nodes;
    vector<string> edges;
    
    // 生成节点ID
    string getNodeId(TreeNode* node) {
        if (!node) return "";
        if (nodeIdMap.find(node) == nodeIdMap.end()) {
            nodeIdMap[node] = to_string(nodeIdCounter++);
        }
        return nodeIdMap[node];
    }
    
    // 添加节点到JSON
    void addNode(TreeNode* node, const string& color = "", const string& shape = "") {
        if (!node) return;
        
        string id = getNodeId(node);
        string nodeStr = "{\"id\":\"" + id + "\", \"label\":\"" + to_string(node->val) + "\"";
        
        if (!color.empty()) {
            nodeStr += ", \"color\":\"" + color + "\"";
        }
        
        if (!shape.empty()) {
            nodeStr += ", \"shape\":\"" + shape + "\"";
        }
        
        nodeStr += "}";
        nodes.push_back(nodeStr);
    }
    
    // 添加边到JSON
    void addEdge(TreeNode* from, TreeNode* to, const string& color = "", const string& label = "") {
        if (!from || !to) return;
        
        string edgeStr = "{\"from\":\"" + getNodeId(from) + "\", \"to\":\"" + getNodeId(to) + "\"";
        
        if (!color.empty()) {
            edgeStr += ", \"color\":\"" + color + "\"";
        }
        
        if (!label.empty()) {
            edgeStr += ", \"label\":\"" + label + "\"";
        }
        
        edgeStr += "}";
        edges.push_back(edgeStr);
    }
    
    // 遍历二叉树，构建节点和边
    void buildTreeGraph(TreeNode* root) {
        if (!root) return;
        
        queue<TreeNode*> q;
        q.push(root);
        addNode(root, "lightblue", "circle");
        
        while (!q.empty()) {
            TreeNode* current = q.front();
            q.pop();
            
            if (current->left) {
                addNode(current->left, "lightgreen", "circle");
                addEdge(current, current->left, "green", "L");
                q.push(current->left);
            }
            
            if (current->right) {
                addNode(current->right, "orange", "circle");
                addEdge(current, current->right, "red", "R");
                q.push(current->right);
            }
        }
    }
    
public:
    // 生成完整的图格式JSON
    string generateGraphJson(TreeNode* root) {
        if (!root) {
            return "{\"kind\":{\"graph\":true},\"nodes\":[],\"edges\":[]}";
        }
        
        // 重置状态
        nodeIdCounter = 1;
        nodeIdMap.clear();
        nodes.clear();
        edges.clear();
        
        // 构建图
        buildTreeGraph(root);
        
        // 组装JSON
        ostringstream json;
        json << "{";
        json << "\"kind\": {\"graph\": true},";
        
        // 添加节点数组
        json << "\"nodes\": [";
        for (size_t i = 0; i < nodes.size(); i++) {
            if (i > 0) json << ",";
            json << nodes[i];
        }
        json << "],";
        
        // 添加边数组
        json << "\"edges\": [";
        for (size_t i = 0; i < edges.size(); i++) {
            if (i > 0) json << ",";
            json << edges[i];
        }
        json << "]";
        
        json << "}";
        
        return json.str();
    }
    
    // 生成二叉树遍历的可视化（包括遍历顺序）
    string generateTraversalGraph(TreeNode* root, const string& traversalType) {
        if (!root) {
            return "{\"kind\":{\"graph\":true},\"nodes\":[],\"edges\":[]}";
        }
        
        // 重置状态
        nodeIdCounter = 1;
        nodeIdMap.clear();
        nodes.clear();
        edges.clear();
        
        // 遍历顺序标记
        vector<int> traversalOrder;
        
        if (traversalType == "preorder") {
            preorderTraversal(root, traversalOrder);
        } else if (traversalType == "inorder") {
            inorderTraversal(root, traversalOrder);
        } else if (traversalType == "postorder") {
            postorderTraversal(root, traversalOrder);
        } else if (traversalType == "level") {
            levelOrderTraversal(root, traversalOrder);
        }
        
        // 构建带有遍历顺序颜色的图
        buildTraversalGraph(root, traversalOrder, traversalType);
        
        // 组装JSON
        ostringstream json;
        json << "{";
        json << "\"kind\": {\"graph\": true},";
        
        json << "\"nodes\": [";
        for (size_t i = 0; i < nodes.size(); i++) {
            if (i > 0) json << ",";
            json << nodes[i];
        }
        json << "],";
        
        json << "\"edges\": [";
        for (size_t i = 0; i < edges.size(); i++) {
            if (i > 0) json << ",";
            json << edges[i];
        }
        json << "]";
        
        json << "}";
        
        return json.str();
    }
    
private:
    // 遍历算法
    void preorderTraversal(TreeNode* root, vector<int>& order) {
        if (!root) return;
        order.push_back(root->val);
        preorderTraversal(root->left, order);
        preorderTraversal(root->right, order);
    }
    
    void inorderTraversal(TreeNode* root, vector<int>& order) {
        if (!root) return;
        inorderTraversal(root->left, order);
        order.push_back(root->val);
        inorderTraversal(root->right, order);
    }
    
    void postorderTraversal(TreeNode* root, vector<int>& order) {
        if (!root) return;
        postorderTraversal(root->left, order);
        postorderTraversal(root->right, order);
        order.push_back(root->val);
    }
    
    void levelOrderTraversal(TreeNode* root, vector<int>& order) {
        if (!root) return;
        queue<TreeNode*> q;
        q.push(root);
        while (!q.empty()) {
            TreeNode* node = q.front();
            q.pop();
            order.push_back(node->val);
            if (node->left) q.push(node->left);
            if (node->right) q.push(node->right);
        }
    }
    
    // 构建遍历图
    void buildTraversalGraph(TreeNode* root, const vector<int>& order, const string& traversalType) {
        if (!root) return;
        
        queue<TreeNode*> q;
        q.push(root);
        
        // 颜色映射
        unordered_map<int, string> colorMap = {
            {1, "#FF9999"},  // 第一个访问
            {2, "#FFB366"},  // 第二个访问
            {3, "#FFFF99"},  // 第三个访问
            {4, "#99FF99"},  // 第四个访问
            {5, "#99FFFF"},  // 第五个访问
            {6, "#9999FF"},  // 第六个访问
            {7, "#CC99FF"}   // 第七个访问
        };
        
        while (!q.empty()) {
            TreeNode* current = q.front();
            q.pop();
            
            // 查找当前节点在遍历顺序中的位置
            int pos = 1;
            for (int val : order) {
                if (val == current->val) break;
                pos++;
            }
            
            // 选择颜色
            string color = (pos <= 7) ? colorMap[pos] : "lightblue";
            string label = to_string(current->val) + "(" + to_string(pos) + ")";
            
            // 添加节点
            string id = getNodeId(current);
            string nodeStr = "{\"id\":\"" + id + "\", \"label\":\"" + label + "\"";
            nodeStr += ", \"color\":\"" + color + "\"";
            nodeStr += "}";
            nodes.push_back(nodeStr);
            
            // 处理子节点
            if (current->left) {
                addEdge(current, current->left, "gray", "L");
                q.push(current->left);
            }
            if (current->right) {
                addEdge(current, current->right, "gray", "R");
                q.push(current->right);
            }
        }
    }
};

// 创建示例二叉树
/*
        1
       / \
      2   3
     / \   \
    4   5   6
   /       / \
  7       8   9
*/
TreeNode* createSampleTree() {
    TreeNode* node7 = new TreeNode(7);
    TreeNode* node8 = new TreeNode(8);
    TreeNode* node9 = new TreeNode(9);
    TreeNode* node4 = new TreeNode(4, node7, nullptr);
    TreeNode* node5 = new TreeNode(5);
    TreeNode* node6 = new TreeNode(6, node8, node9);
    TreeNode* node2 = new TreeNode(2, node4, node5);
    TreeNode* node3 = new TreeNode(3, nullptr, node6);
    TreeNode* root = new TreeNode(1, node2, node3);
    return root;
}

// 清理二叉树内存
void deleteTree(TreeNode* root) {
    if (!root) return;
    deleteTree(root->left);
    deleteTree(root->right);
    delete root;
}

int main() {
    // 创建示例二叉树
    TreeNode* root = createSampleTree();
    
    // 创建JSON构建器
    GraphJsonBuilder builder;
    
    // 示例1：基本二叉树结构可视化
    cout << "=== 基本二叉树结构可视化 ===" << endl;
    string graphJson1 = builder.generateGraphJson(root);
    cout << graphJson1 << endl << endl;
    
    // 设置断点1：在这里可视化graphJson1
    // 在调试器中右键graphJson1 -> "Debug Visualizer: Visualize"
    
    // 示例2：前序遍历可视化
    cout << "=== 前序遍历可视化 ===" << endl;
    string graphJson2 = builder.generateTraversalGraph(root, "preorder");
    cout << "前序遍历JSON（数字表示遍历顺序）:" << endl;
    cout << graphJson2 << endl << endl;
    
    // 示例3：中序遍历可视化
    cout << "=== 中序遍历可视化 ===" << endl;
    string graphJson3 = builder.generateTraversalGraph(root, "inorder");
    cout << "中序遍历JSON（数字表示遍历顺序）:" << endl;
    cout << graphJson3 << endl << endl;
    
    // 示例4：层序遍历可视化
    cout << "=== 层序遍历可视化 ===" << endl;
    string graphJson4 = builder.generateTraversalGraph(root, "level");
    cout << "层序遍历JSON（数字表示遍历顺序）:" << endl;
    cout << graphJson4 << endl << endl;
    
    // 示例5：最小二叉树的简单示例（符合你提供的格式）
    cout << "=== 简单示例（符合提供的格式）===" << endl;
    string simpleGraphJson = 
        "{\"kind\":{\"graph\":true},"
        "\"nodes\":["
            "{\"id\":\"1\",\"label\":\"1\"},"
            "{\"id\":\"2\",\"label\":\"2\",\"color\":\"orange\"},"
            "{\"id\":\"3\",\"label\":\"3\"}"
        "],"
        "\"edges\":["
            "{\"from\":\"1\",\"to\":\"2\",\"color\":\"red\"},"
            "{\"from\":\"1\",\"to\":\"3\"}"
        "]}";
    cout << simpleGraphJson << endl << endl;
    
    // 示例6：手动构建特定二叉树
    cout << "=== 手动构建自定义二叉树可视化 ===" << endl;
    TreeNode* customRoot = new TreeNode(10);
    customRoot->left = new TreeNode(5);
    customRoot->right = new TreeNode(15);
    customRoot->left->left = new TreeNode(3);
    customRoot->left->right = new TreeNode(7);
    customRoot->right->right = new TreeNode(20);
    
    string customJson = builder.generateGraphJson(customRoot);
    cout << "自定义二叉树:" << endl << customJson << endl;
    
    // 清理内存
    deleteTree(root);
    deleteTree(customRoot);
    
    return 0;
}
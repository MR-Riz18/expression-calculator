#pragma once
// TreeLayout.h — works out x and y for every node (Phase 5). No SFML here, so it can be tested alone.
#include <vector>
#include <string>
#include <algorithm>
#include "Node.h"
using namespace std;

struct PlacedNode {
    string text;
    float x, y;
    int parent;        // index of parent in the list, -1 for the root
    bool isOperator;
};

struct TreeLayout {
    vector<PlacedNode> nodes;
    float radius = 28.f;
};

// Walks the tree in inorder. x = inorder position, y = depth (both scaled later).
// Returns the index of the node it placed, so the parent can link its children.
inline int placeNodes(const Node *n, int depth, vector<PlacedNode> &out) {
    if (!n) return -1;
    int l = placeNodes(n->left, depth + 1, out);
    int me = static_cast<int>(out.size());
    out.push_back({n->value, static_cast<float>(me), static_cast<float>(depth), -1, n->left != nullptr});
    int r = placeNodes(n->right, depth + 1, out);
    if (l >= 0) out[l].parent = me;
    if (r >= 0) out[r].parent = me;
    return me;
}

inline TreeLayout computeLayout(const Node *root, float width, float height) {
    TreeLayout L;
    if (!root) return L;
    placeNodes(root, 0, L.nodes);

    const float margin = 50.f;
    int n = static_cast<int>(L.nodes.size());
    int maxDepth = 0;
    for (const PlacedNode &p : L.nodes) maxDepth = max(maxDepth, static_cast<int>(p.y));

    // Wide spacing first; only shrink when the tree would not fit the window.
    float hGap = 90.f;
    if (n > 1) hGap = min(hGap, (width - 2 * margin) / (n - 1));
    float vGap = 100.f;
    if (maxDepth > 0) vGap = min(vGap, (height - 2 * margin) / maxDepth);

    // Centre the whole tree horizontally.
    float treeWidth = hGap * (n - 1);
    float left = (width - treeWidth) / 2.f;

    for (PlacedNode &p : L.nodes) {
        p.x = left + p.x * hGap;
        p.y = margin + p.y * vGap;
    }
    L.radius = min(28.f, hGap / 2.f - 3.f);   // never wider than the gap, so circles cannot touch
    if (L.radius < 8.f) L.radius = 8.f;
    return L;
}

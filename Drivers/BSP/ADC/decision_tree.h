// decision_tree.h
#ifndef DECISION_TREE_H
#define DECISION_TREE_H

#define N_NODES 27

typedef struct {
    int feature;
    float threshold;
    int left;
    int right;
    int class_label;
} TreeNode;

// 声明数组（不分配空间）
extern const TreeNode decision_tree[N_NODES];

#endif
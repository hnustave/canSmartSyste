import pandas as pd
import numpy as np
from sklearn.tree import DecisionTreeClassifier
from sklearn.model_selection import train_test_split

# ---------- 1. 加载原始数据 ----------
df = pd.read_csv('adc_data.csv')        # 你的串口采集文件
adc = df['adc'].values
label = df['label'].values

# ---------- 2. 滑动窗口特征提取 ----------
WINDOW = 10
X, y = [], []
for i in range(len(adc) - WINDOW + 1):
    win = adc[i:i+WINDOW]
    mean = np.mean(win)
    std = np.std(win)
    maxv = np.max(win)
    minv = np.min(win)
    ptp = maxv - minv
    diff_mean = np.mean(np.diff(win))
    X.append([mean, std, maxv, minv, ptp, diff_mean])
    y.append(label[i + WINDOW - 1])

X = np.array(X)
y = np.array(y)

# ---------- 3. 训练决策树 ----------
X_train, X_test, y_train, y_test = train_test_split(X, y, test_size=0.3, random_state=42)
tree = DecisionTreeClassifier(max_depth=4)
tree.fit(X_train, y_train)
print('测试集准确率:', tree.score(X_test, y_test))

# ---------- 4. 导出为 C 头文件 ----------
def export_tree_to_c(model, filename='decision_tree.h'):
    left = model.tree_.children_left
    right = model.tree_.children_right
    threshold = model.tree_.threshold
    feature = model.tree_.feature
    value = model.tree_.value
    n_nodes = model.tree_.node_count

    with open(filename, 'w') as f:
        f.write('// Decision tree exported from sklearn\n')
        f.write('#define N_NODES {}\n\n'.format(n_nodes))
        f.write('typedef struct {\n')
        f.write('    int feature;\n')
        f.write('    float threshold;\n')
        f.write('    int left;\n')
        f.write('    int right;\n')
        f.write('    int class_label;\n')
        f.write('} TreeNode;\n\n')
        f.write('const TreeNode decision_tree[N_NODES] = {\n')
        for i in range(n_nodes):
            if left[i] == -1:   # leaf node
                feat_val = -1
                leaf_class = np.argmax(value[i])
            else:
                feat_val = feature[i]
                leaf_class = -1
            f.write('    {{ {:d}, {:.4f}f, {:d}, {:d}, {:d} }},\n'.format(
                feat_val, threshold[i], left[i], right[i], leaf_class))
        f.write('};\n')
    print(f'Tree exported to {filename}')

export_tree_to_c(tree, 'decision_tree.h')
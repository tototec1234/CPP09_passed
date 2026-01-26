# Ford-Johnsonアルゴリズム：再帰構造の全体像

## 入力配列

```
{2, 11, 0, 17, 8, 16, 6, 15, 3, 10, 1, 21, 9, 18, 14, 19, 5, 12, 4, 20, 7, 13}
```

**要素数**: 22（偶数）

---

## 再帰構造の全体像

Ford-Johnsonアルゴリズムは、**再帰的にペアを作成し、大きい方（a要素）をソート**します。各再帰レベルで「要素」の概念が変わります：

- **Level 1**: 要素 = 1つの数値
- **Level 2**: 要素 = 2つの数値のペア
- **Level 3**: 要素 = 4つの数値のペア
- **Level 4**: 要素 = 8つの数値のペア
- **Level 5**: 要素 = 16つの数値のペア（22要素では形成不可）

---

## 再帰構造の階層図

### 図1: Level 0 → Level 1（最初のペアリング）

```mermaid
graph TD
    A["Level 0<br/>初期配列<br/>22要素"] --> B["Level 1<br/>ペアリング<br/>11ペア"]
    
    B --> C1["ペア1<br/>(2,11)"]
    B --> C2["ペア2<br/>(0,17)"]
    B --> C3["ペア3<br/>(8,16)"]
    B --> C4["ペア4<br/>(6,15)"]
    B --> C5["ペア5<br/>(3,10)"]
    B --> C6["ペア6<br/>(1,21)"]
    B --> C7["ペア7<br/>(9,18)"]
    B --> C8["ペア8<br/>(14,19)"]
    B --> C9["ペア9<br/>(5,12)"]
    B --> C10["ペア10<br/>(4,20)"]
    B --> C11["ペア11<br/>(7,13)"]
    
    B --> D["Level 2開始<br/>a要素を再帰的にソート<br/>a要素: 11,17,16,15,10,21,18,19,12,20,13"]
    
    style A fill:#e1f5ff
    style B fill:#fff4e1
    style D fill:#fff4e1
```

### 図2: Level 2-1（a要素のペアリング）

```mermaid
graph TD
    D["Level 2-1<br/>ペアリング<br/>5ペア + 1余り"] --> E1["ペア1<br/>(11,17)"]
    D --> E2["ペア2<br/>(15,16)"]
    D --> E3["ペア3<br/>(10,21)"]
    D --> E4["ペア4<br/>(18,19)"]
    D --> E5["ペア5<br/>(12,20)"]
    D --> E6["余り<br/>13"]
    
    D --> F["Level 2-2開始<br/>a要素のa要素を再帰<br/>a要素: 17,16,21,19,20"]
    
    style D fill:#fff4e1
    style F fill:#fff4e1
```

### 図3: Level 2-2（a要素のa要素の再帰）

```mermaid
graph TD
    F["Level 2-2-1<br/>ペアリング<br/>2ペア + 1余り"] --> G1["ペア1<br/>(16,17)"]
    F --> G2["ペア2<br/>(19,21)"]
    F --> G3["余り<br/>20"]
    
    F --> H["Level 2-2-2<br/>さらに再帰<br/>a要素: 17,21"]
    
    H --> I["Level 2-2-2-1<br/>ペアリング<br/>1ペア"]
    I --> I1["ペア1<br/>(17,21)"]
    
    I --> J["Level 2-2-2-2<br/>終了<br/>ソート済み: 17,21"]
    
    J --> K["Level 2-2-3<br/>余り要素20を挿入<br/>結果: 17,20,21"]
    
    K --> L["Level 2-2-4<br/>b要素を挿入<br/>b₁=16, b₂=19<br/>結果: 16,17,19,20,21"]
    
    style F fill:#fff4e1
    style H fill:#fff4e1
    style J fill:#e8f5e9
```

### 図4: Level 2-3以降（最終マージと挿入）

```mermaid
graph TD
    L["Level 2-2-4完了<br/>16,17,19,20,21"] --> M["Level 2-3<br/>余り要素13を挿入<br/>結果: 13,16,17,19,20,21"]
    
    M --> N["Level 2-4<br/>b要素を挿入<br/>Jacobsthal順<br/>b₁=11, b₂=15, b₃=10, b₄=18, b₅=12<br/>結果: 10,12,13,15,16,17,18,19,20,21"]
    
    N --> O["Level 1-2<br/>b要素を挿入<br/>Jacobsthal順<br/>b₁=2, b₂=0, b₃=8, ..., b₁₁=7<br/>最終結果: ソート済み配列"]
    
    style M fill:#fff4e1
    style N fill:#fff4e1
    style O fill:#e8f5e9
```

### 全体の流れ（簡略版）

```mermaid
graph LR
    A["Level 0<br/>22要素"] --> B["Level 1<br/>11ペア"]
    B --> C["Level 2<br/>a要素再帰"]
    C --> D["Level 2-2<br/>a要素のa要素再帰"]
    D --> E["Level 2-2-2<br/>最終ペア"]
    E --> F["ソート済み"]
    F --> G["余り要素挿入"]
    G --> H["b要素挿入<br/>Jacobsthal順"]
    H --> I["最終結果<br/>ソート済み"]
    
    style A fill:#e1f5ff
    style B fill:#fff4e1
    style C fill:#fff4e1
    style D fill:#fff4e1
    style E fill:#fff4e1
    style F fill:#e8f5e9
    style I fill:#e8f5e9
```

---

## 各再帰レベルでの「要素」の概念

### Level 1: 要素 = 1つの数値

```
要素1: 2
要素2: 11
要素3: 0
...
要素22: 13
```

### Level 2: 要素 = 2つの数値のペア

```
要素1: (2, 11)  → b₁=2, a₁=11
要素2: (0, 17)  → b₂=0, a₂=17
要素3: (8, 16)  → b₃=8, a₃=16
...
要素11: (7, 13) → b₁₁=7, a₁₁=13
```

### Level 2-2: 要素 = 2つの数値のペア（a要素のa要素）

```
要素1: (16, 17) → b₁=16, a₁=17
要素2: (19, 21) → b₂=19, a₂=21
余り: 20
```

### Level 2-2-2: 要素 = 2つの数値のペア（さらに再帰）

```
要素1: (17, 21) → b₁=17, a₁=21
```

---

## 重要なポイント

### 1. ラベルの再定義

各再帰レベルで、**b/aラベルは再定義**されます。

- **Level 1**: b₁=2, a₁=11
- **Level 2**: b₁=11, a₁=17（Level 1のa₁=11が、Level 2ではb₁になる）
- **Level 2-2**: b₁=16, a₁=17（Level 2のa₁=17が、Level 2-2ではa₁になる）

### 2. 余り要素の扱い

- **Level 2-1**: 余り要素 = 13
- **Level 2-2-1**: 余り要素 = 20

余り要素は、その再帰レベルでのb要素として扱われますが、対応するa要素がありません。

### 3. マージ操作の順序

1. **再帰的にa要素をソート**（最も深いレベルまで）
2. **余り要素を挿入**（該当するレベルで）
3. **b要素を挿入**（Jacobsthal順で）

### 4. Level 2-2-5の誤りについて

元のドキュメントの「Level 2-2-5: {13}をマージ」は誤りです。

- **13**は**Level 2-1の余り要素**です
- Level 2-2-5で処理するのは不適切です
- 正しくは、**Level 2-3で処理**されます

---

## 修正後の正しい流れ

```
Level 2-2-2-2: ソート済み {17, 21}
    ↓
Level 2-2-3: 余り要素20を挿入 → {17, 20, 21}
    ↓
Level 2-2-4: b要素 {16, 19} を挿入 → {16, 17, 19, 20, 21}
    ↓
Level 2-3: 余り要素13を挿入 → {13, 16, 17, 19, 20, 21}
    ↓
Level 2-4: b要素 {11, 15, 10, 18, 12} を挿入（Jacobsthal順）
    ↓
Level 1-2: b要素 {2, 0, 8, 6, 3, 1, 9, 14, 5, 4, 7} を挿入（Jacobsthal順）
```

---

## 参考

- [Ford-Johnson Algorithm: Human Explanation & Visualisation](https://dev.to/emuminov/human-explanation-and-step-by-step-visualisation-of-the-ford-johnson-algorithm-5g91)
- The Art of Computer Programming, Volume 3: Sorting and Searching, Section 5.3.1

# 4要素をソートするための比較の決定木

## 概要

4要素（a, b, c, d）をソートするための**比較の決定木（decision tree）**を示す。  
最適な比較回数は **5回**（最悪ケース）。  
Ford–Johnson アルゴリズムの理解や、小さい n での比較回数の検証に役立つ。

---

## Mermaid による決定木（簡略版）

```mermaid
graph TD
    Start["開始: a, b, c, d"] --> C1{"a < b?"}
    
    C1 -->|Yes| C2a{"c < d?"}
    C1 -->|No| C2b{"c < d?"}
    
    C2a -->|Yes| C3a{"a < c?"}
    C2a -->|No| C3b{"a < d?"}
    
    C2b -->|Yes| C3c{"b < c?"}
    C2b -->|No| C3d{"b < d?"}
    
    C3a -->|Yes| C4a{"b < c?"}
    C3a -->|No| C4b{"a < d?"}
    
    C3b -->|Yes| C4c{"b < d?"}
    C3b -->|No| C4d{"a < c?"}
    
    C3c -->|Yes| C4e{"a < c?"}
    C3c -->|No| C4f{"b < d?"}
    
    C3d -->|Yes| C4g{"a < d?"}
    C3d -->|No| C4h{"b < c?"}
    
    C4a -->|Yes| C5a{"b < d?"}
    C4a -->|No| C5b{"a < d?"}
    
    C4b -->|Yes| Result1["結果: c < a < d < b"]
    C4b -->|No| Result2["結果: d < a < c < b"]
    
    C4c -->|Yes| Result3["結果: d < a < b < c"]
    C4c -->|No| Result4["結果: d < b < a < c"]
    
    C4d -->|Yes| Result5["結果: c < a < b < d"]
    C4d -->|No| Result6["結果: c < b < a < d"]
    
    C4e -->|Yes| C5c{"b < d?"}
    C4e -->|No| C5d{"a < d?"}
    
    C4f -->|Yes| Result7["結果: c < b < d < a"]
    C4f -->|No| Result8["結果: d < b < c < a"]
    
    C4g -->|Yes| Result9["結果: d < a < c < b"]
    C4g -->|No| Result10["結果: d < c < a < b"]
    
    C4h -->|Yes| Result11["結果: c < b < a < d"]
    C4h -->|No| Result12["結果: c < a < b < d"]
    
    C5a -->|Yes| Result13["結果: a < b < c < d"]
    C5a -->|No| Result14["結果: a < b < d < c"]
    
    C5b -->|Yes| Result15["結果: a < d < b < c"]
    C5b -->|No| Result16["結果: d < a < b < c"]
    
    C5c -->|Yes| Result17["結果: a < b < c < d"]
    C5c -->|No| Result18["結果: a < c < b < d"]
    
    C5d -->|Yes| Result19["結果: a < d < c < b"]
    C5d -->|No| Result20["結果: d < a < c < b"]
    
    style Start fill:#e1f5ff
    style Result13 fill:#c8e6c9
    style Result17 fill:#c8e6c9
```

**注**: 完全な決定木は24通り（4!）の結果を持つため、ここでは主要なパスのみを示している。

---

## アスキーアートによる決定木（主要パス）

```
                          開始: [a, b, c, d]
                               |
                    ┌──────────┴──────────┐
                    │                     │
                 a < b?                a < b?
                    │                     │
        ┌───────────┴───────────┐  ┌─────┴─────┐
        │                       │  │           │
      Yes                      No  Yes        No
        │                       │  │           │
    ┌───┴───┐               ┌───┴───┐     ┌───┴───┐
    │       │               │       │     │       │
  c < d?  c < d?          c < d?  c < d? c < d?  c < d?
    │       │               │       │     │       │
  Yes     No              Yes     No   Yes     No
    │       │               │       │     │       │
┌───┴───┐   │           ┌───┴───┐   │ ┌───┴───┐   │
│       │   │           │       │   │ │       │   │
a < c?  a < d?        b < c?  b < d? │ │       │   │
│       │   │           │       │   │ │       │   │
│   ┌───┴───┴───┐   ┌───┴───┐   │ │ │       │   │
│   │           │   │       │   │ │ │       │   │
Yes No         Yes No     Yes No │ │ │       │   │
│   │           │   │       │   │ │ │       │   │
│   │           │   │       │   │ │ │       │   │
... ...       ... ...     ... ... │ │ │       │   │
（以下、各パスで最大5回の比較まで続く）
```

---

## 簡潔版（Ford–Johnson の流れ）

### Ford–Johnson による 4要素のソート

```
ステップ1: ペア作成
  (a, b) をペア、c と d を比較 → 1回
  (c, d) をペア（c < d と仮定）

ステップ2: ペア内ソート
  a と b を比較 → 1回（合計2回）
  c と d は既に比較済み

ステップ3: Main chain と Pend
  Main chain: [a, c]（大きい方）
  Pend: [b, d]（小さい方）

ステップ4: Main chain を再帰的にソート
  a と c を比較 → 1回（合計3回）
  → Main chain: [a, c] または [c, a]

ステップ5: Pend の挿入（Jacobsthal 順）
  b₁ を先頭に挿入（比較不要）→ 合計3回
  b₂ (d) を挿入: 二分探索で位置決定 → 1-2回
  → 合計: 4-5回
```

---

## 比較回数の分析

### 最悪ケース

- **5回の比較**が必要
- 例: すべての比較が深いパスを通る場合

### 最良ケース

- **4回の比較**で済む場合がある
- Ford–Johnson では、最適化により **4回** を達成可能

### 平均ケース

- 約 **4.67回**（24通りの並び順の平均）

---

## Ford–Johnson アルゴリズムとの関係

Ford–Johnson で 4要素をソートする場合：

1. **ペア作成**: (a, b) と (c, d) の2ペア
   - 各ペア内で比較: 2回
2. **Main chain / Pend**: 
   - Main: [max(a,b), max(c,d)]
   - Pend: [min(a,b), min(c,d)]
3. **再帰**: Main chain（2要素）を Ford–Johnson でソート
   - 2要素なので、1回の比較でソート可能
4. **挿入**: Pend を Jacobsthal 順で挿入
   - b₁ を先頭に挿入（比較不要）
   - b₂ を二分探索で挿入（1-2回）
   - 合計: **4-5回の比較**

→ Ford–Johnson は **最適（4-5回）** を達成する！

---

## 実装例（Ford–Johnson 風の疑似コード）

```cpp
void sort4_FordJohnson(int& a, int& b, int& c, int& d) {
    // ステップ1: ペア作成とペア内ソート
    if (a > b) std::swap(a, b);  // 比較1
    if (c > d) std::swap(c, d);  // 比較2
    
    // ステップ2: Main chain と Pend
    int main1 = b;  // max(a, b)
    int main2 = d;  // max(c, d)
    int pend1 = a;  // min(a, b)
    int pend2 = c;  // min(c, d)
    
    // ステップ3: Main chain を再帰的にソート
    if (main1 > main2) std::swap(main1, main2);  // 比較3
    
    // ステップ4: Pend の挿入（Jacobsthal 順: b₁, b₂）
    // b₁ (pend1) を先頭に挿入（比較不要）
    std::vector<int> main_chain = {pend1, main1, main2};
    
    // b₂ (pend2) を二分探索で挿入
    size_t pos = binarySearch(main_chain, pend2, 0, 3);  // 比較4-5
    main_chain.insert(main_chain.begin() + pos, pend2);
    
    // 結果を a, b, c, d に戻す
    a = main_chain[0];
    b = main_chain[1];
    c = main_chain[2];
    d = main_chain[3];
}
```

---

## TAOCP との対応

- **Section 5.3.1** では、小さい n での比較回数が表で示されている。
- 4要素の場合、**S(4) = 5**（最悪ケースで5回の比較が必要）。
- Ford–Johnson は **4-5回**で可能（最適に近い）。

---

## まとめ

| 項目 | 値 |
|------|-----|
| **要素数** | 4 |
| **並び順の数** | 24通り（4!） |
| **最悪比較回数** | 5回 |
| **最良比較回数** | 4回 |
| **Ford–Johnson の比較回数** | 4-5回（最適に近い） |
| **理論的下限 S(4)** | 5回（最悪ケース） |

**Ford–Johnson は 4要素の場合、最適（4-5回）に近い結果を達成する！**

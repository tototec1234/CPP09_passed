# 5要素をソートするための比較の決定木

## 概要

5要素（a, b, c, d, e）をソートするための**比較の決定木（decision tree）**を示す。  
最適な比較回数は **7回**（最悪ケース）。  
**TAOCP Section 5.3.1 で有名な例**で、Ford–Johnson アルゴリズムが最適（7回）を達成する。

---

## Mermaid による決定木（主要パスのみ）

```mermaid
graph TD
    Start["開始: a, b, c, d, e"] --> C1{"a < b?"}
    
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
    
    C4a -->|Yes| C5a{"b < e?"}
    C4a -->|No| C5b{"a < e?"}
    
    C4b -->|Yes| C5c{"c < e?"}
    C4b -->|No| C5d{"a < e?"}
    
    C4c -->|Yes| C5e{"d < e?"}
    C4c -->|No| C5f{"b < e?"}
    
    C4d -->|Yes| C5g{"c < e?"}
    C4d -->|No| C5h{"a < e?"}
    
    C4e -->|Yes| C5i{"b < e?"}
    C4e -->|No| C5j{"a < e?"}
    
    C4f -->|Yes| C5k{"c < e?"}
    C4f -->|No| C5l{"b < e?"}
    
    C4g -->|Yes| C5m{"d < e?"}
    C4g -->|No| C5n{"a < e?"}
    
    C4h -->|Yes| C5o{"c < e?"}
    C4h -->|No| C5p{"b < e?"}
    
    C5a -->|Yes| C6a{"c < e?"}
    C5a -->|No| C6b{"b < d?"}
    
    C5b -->|Yes| C6c{"a < d?"}
    C5b -->|No| C6d{"e < c?"}
    
    C5c -->|Yes| Result1["結果例"]
    C5c -->|No| Result2["結果例"]
    
    C6a -->|Yes| C7a{"d < e?"}
    C6a -->|No| C7b{"c < d?"}
    
    C6b -->|Yes| Result3["結果例"]
    C6b -->|No| Result4["結果例"]
    
    C7a -->|Yes| Result5["結果: a < b < c < d < e"]
    C7a -->|No| Result6["結果例"]
    
    C7b -->|Yes| Result7["結果例"]
    C7b -->|No| Result8["結果例"]
    
    style Start fill:#e1f5ff
    style Result5 fill:#c8e6c9
```

**注**: 完全な決定木は120通り（5!）の結果を持つため、ここでは主要なパスのみを示している。  
**TAOCP では、5要素を7回の比較でソートする具体的な手順が詳しく説明されている。**

---

## アスキーアートによる決定木（概念図）

```
                          開始: [a, b, c, d, e]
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
（各パスで最大7回の比較まで続く）
```

---

## 簡潔版（Ford–Johnson の流れ）

### Ford–Johnson による 5要素のソート

```
ステップ1: ペア作成
  (a, b) をペア
  (c, d) をペア
  e が余る（奇数個）

ステップ2: ペア内ソート
  a と b を比較 → 1回
  c と d を比較 → 1回（合計2回）

ステップ3: Main chain と Pend
  Main chain: [max(a,b), max(c,d)]
  Pend: [min(a,b), min(c,d)]
  余り: e

ステップ4: Main chain を再帰的にソート
  max(a,b) と max(c,d) を比較 → 1回（合計3回）
  → Main chain: [小, 大] の順

ステップ5: Pend の挿入（Jacobsthal 順）
  b₁ を先頭に挿入（比較不要）→ 合計3回
  b₂ を二分探索で挿入 → 1-2回（合計4-5回）
  
ステップ6: 余り要素 e の挿入
  e を二分探索で挿入 → 1-2回
  → 合計: 5-7回
```

---

## 比較回数の分析

### 最悪ケース

- **7回の比較**が必要
- **TAOCP Section 5.3.1 で証明されている最適値**

### 最良ケース

- **6回の比較**で済む場合がある
- Ford–Johnson では、最適化により **7回以下** を達成

### 平均ケース

- 約 **6.67回**（120通りの並び順の平均）

---

## Ford–Johnson アルゴリズムとの関係

Ford–Johnson で 5要素をソートする場合：

1. **ペア作成**: (a, b) と (c, d) の2ペア、e が余る
   - 各ペア内で比較: 2回
2. **Main chain / Pend**: 
   - Main: [max(a,b), max(c,d)]
   - Pend: [min(a,b), min(c,d)]
   - 余り: e
3. **再帰**: Main chain（2要素）を Ford–Johnson でソート
   - 2要素なので、1回の比較でソート可能
4. **挿入**: Pend を Jacobsthal 順で挿入
   - b₁ を先頭に挿入（比較不要）
   - b₂ を二分探索で挿入（1-2回）
5. **余り要素の挿入**: e を二分探索で挿入（1-2回）
   - 合計: **5-7回の比較**

→ Ford–Johnson は **最適（7回）** を達成する！

---

## TAOCP Section 5.3.1 での 5要素の例

TAOCP では、**5要素を7回の比較でソートする具体的な手順**が詳しく説明されている：

1. **最初の2回の比較**: 2つのペアを作成
2. **3回目の比較**: 大きい方の要素を比較して main chain をソート
3. **4-7回目の比較**: Pend と余り要素を Jacobsthal 順で挿入

この例は、**Ford–Johnson が小さい n で最適**であることを示す重要な例として頻繁に引用される。

---

## 実装例（Ford–Johnson 風の疑似コード）

```cpp
void sort5_FordJohnson(int& a, int& b, int& c, int& d, int& e) {
    // ステップ1: ペア作成とペア内ソート
    if (a > b) std::swap(a, b);  // 比較1
    if (c > d) std::swap(c, d);  // 比較2
    
    // ステップ2: Main chain と Pend
    int main1 = b;  // max(a, b)
    int main2 = d;  // max(c, d)
    int pend1 = a;  // min(a, b)
    int pend2 = c;  // min(c, d)
    int odd = e;    // 余り要素
    
    // ステップ3: Main chain を再帰的にソート
    if (main1 > main2) std::swap(main1, main2);  // 比較3
    
    // ステップ4: Pend の挿入（Jacobsthal 順: b₁, b₂）
    // b₁ (pend1) を先頭に挿入（比較不要）
    std::vector<int> main_chain = {pend1, main1, main2};
    
    // b₂ (pend2) を二分探索で挿入
    size_t pos = binarySearch(main_chain, pend2, 0, 3);  // 比較4-5
    main_chain.insert(main_chain.begin() + pos, pend2);
    
    // ステップ5: 余り要素 e を挿入
    pos = binarySearch(main_chain, odd, 0, main_chain.size());  // 比較6-7
    main_chain.insert(main_chain.begin() + pos, odd);
    
    // 結果を a, b, c, d, e に戻す
    a = main_chain[0];
    b = main_chain[1];
    c = main_chain[2];
    d = main_chain[3];
    e = main_chain[4];
}
```

---

## TAOCP との対応

- **Section 5.3.1** では、**5要素を7回の比較でソートする方法**が詳しく説明されている。
- 5要素の場合、**S(5) = 7**（最悪ケースで7回の比較が必要）。
- **Ford–Johnson は 7回で可能** → **最適**！
- この例は、Ford–Johnson の**最適性を証明する重要な例**として頻繁に引用される。

---

## まとめ

| 項目 | 値 |
|------|-----|
| **要素数** | 5 |
| **並び順の数** | 120通り（5!） |
| **最悪比較回数** | 7回 |
| **最良比較回数** | 6回 |
| **Ford–Johnson の比較回数** | 7回（**最適**） |
| **理論的下限 S(5)** | 7回（最悪ケース） |

**Ford–Johnson は 5要素の場合、理論的に可能な最小比較回数（7回）を達成する！**  
これは **TAOCP Section 5.3.1 で有名な例**であり、Ford–Johnson の最適性を示す重要な証拠である。

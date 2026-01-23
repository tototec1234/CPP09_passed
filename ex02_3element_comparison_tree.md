# 3要素をソートするための比較の決定木

## 概要

3要素（a, b, c）をソートするための**比較の決定木（decision tree）**を示す。  
最適な比較回数は **3回**（最悪ケース）。  
Ford–Johnson アルゴリズムの理解や、小さい n での比較回数の検証に役立つ。

---

## Mermaid による決定木

```mermaid
graph TD
    Start["開始: a, b, c"] --> C1{"a < b?"}
    
    C1 -->|Yes| C2a{"a < c?"}
    C1 -->|No| C2b{"b < c?"}
    
    C2a -->|Yes| C3a{"b < c?"}
    C2a -->|No| Result1["結果: c < a < b"]
    
    C2b -->|Yes| C3b{"a < c?"}
    C2b -->|No| Result2["結果: c < b < a"]
    
    C3a -->|Yes| Result3["結果: a < b < c"]
    C3a -->|No| Result4["結果: a < c < b"]
    
    C3b -->|Yes| Result5["結果: b < a < c"]
    C3b -->|No| Result6["結果: b < c < a"]
    
    style Start fill:#e1f5ff
    style Result3 fill:#c8e6c9
    style Result4 fill:#c8e6c9
    style Result5 fill:#c8e6c9
    style Result6 fill:#c8e6c9
    style Result1 fill:#c8e6c9
    style Result2 fill:#c8e6c9
```

---

## アスキーアートによる決定木

```
                    開始: [a, b, c]
                         |
                    ┌────┴────┐
                    │         │
                 a < b?    a < b?
                    │         │
            ┌───────┴───────┐  ┌───────┴───────┐
            │              │  │              │
          Yes            No  Yes            No
            │              │  │              │
        ┌───┴───┐      ┌───┴───┐      ┌───┴───┐
        │       │      │       │      │       │
      a < c?  a < c?  b < c?  b < c?  a < c?  a < c?
        │       │      │       │      │       │
    ┌───┴───┐   │   ┌───┴───┐   │   ┌───┴───┐   │
    │       │   │   │       │   │   │       │   │
  Yes     No  Yes  Yes     No  No  Yes     No  No
    │       │   │   │       │   │   │       │   │
    │       │   │   │       │   │   │       │   │
b < c?   [c<a<b] │ a < c? [c<b<a] │ b < c? [b<c<a]
    │       │   │   │       │   │   │       │   │
 ┌──┴──┐   │   │ ┌──┴──┐   │   │ ┌──┴──┐   │   │
 │     │   │   │ │     │   │   │ │     │   │   │
Yes   No   │   │ Yes  No   │   │ Yes  No   │   │
 │     │   │   │ │     │   │   │ │     │   │   │
 │     │   │   │ │     │   │   │ │     │   │   │
[a<b<c] [a<c<b] │ │ [b<a<c] [b<c<a] │ │ [b<a<c] [b<c<a] │ │
```

---

## 簡潔版（比較の流れ）

```
比較1: a < b?
  ├─ Yes → 比較2: a < c?
  │         ├─ Yes → 比較3: b < c?
  │         │         ├─ Yes → [a < b < c]
  │         │         └─ No  → [a < c < b]
  │         └─ No  → [c < a < b]  (比較3不要)
  │
  └─ No  → 比較2: b < c?
            ├─ Yes → 比較3: a < c?
            │         ├─ Yes → [b < a < c]
            │         └─ No  → [b < c < a]
            └─ No  → [c < b < a]  (比較3不要)
```

---

## 比較回数の分析

### 最悪ケース

- **3回の比較**が必要（すべての葉に到達するまでに3回の比較が必要なパスがある）
- 例: `a < b` (Yes) → `a < c` (Yes) → `b < c` (Yes/No) → 結果

### 最良ケース

- **2回の比較**で済む場合がある
- 例: `a < b` (Yes) → `a < c` (No) → `[c < a < b]`（比較3不要）

### 平均ケース

- 約 **2.67回**（6通りの並び順の平均）

---

## Ford–Johnson アルゴリズムとの関係

Ford–Johnson で 3要素をソートする場合：

1. **ペア作成**: 2要素をペアにし、1要素が余る
   - 例: (a, b) をペア、c が余る
2. **ペア内ソート**: a と b を比較（1回）
   - 例: `a < b` → main chain: [a], pend: [b]
3. **再帰**: main chain が 1要素なので、再帰は不要
4. **挿入**: pend の b を main chain に挿入
   - b を [a] に挿入するには、`b < a?` を比較（1回）
   - 合計: **2回の比較**

→ Ford–Johnson は **最適（2回）** を達成する！

---

## 実装例（C++風の疑似コード）

```cpp
void sort3(int& a, int& b, int& c) {
    // 比較1: a < b?
    if (a < b) {
        // 比較2: a < c?
        if (a < c) {
            // 比較3: b < c?
            if (b < c) {
                // [a < b < c] - 既にソート済み
            } else {
                // [a < c < b] - b と c を交換
                std::swap(b, c);
            }
        } else {
            // [c < a < b] - a と c を交換
            std::swap(a, c);
        }
    } else {
        // 比較2: b < c?
        if (b < c) {
            // 比較3: a < c?
            if (a < c) {
                // [b < a < c] - a と b を交換
                std::swap(a, b);
            } else {
                // [b < c < a] - ローテーション
                int temp = a;
                a = b;
                b = c;
                c = temp;
            }
        } else {
            // [c < b < a] - a と c を交換
            std::swap(a, c);
        }
    }
}
```

---

## TAOCP との対応

- **Section 5.3.1** では、小さい n（特に n = 5）での比較の決定木が詳しく説明されている。
- 3要素の場合、**S(3) = 3**（最悪ケースで3回の比較が必要）だが、Ford–Johnson は **2回**で可能。
- これは、Ford–Johnson が**小さい n で最適**であることの一例。

---

## まとめ

| 項目 | 値 |
|------|-----|
| **要素数** | 3 |
| **最悪比較回数** | 3回 |
| **最良比較回数** | 2回 |
| **Ford–Johnson の比較回数** | 2回（最適） |
| **理論的下限 S(3)** | 3回（最悪ケース） |

**Ford–Johnson は 3要素の場合、最適（2回）を達成する！**

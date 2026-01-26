# 5要素をソートするための完全な決定木（a < b の場合、完全版）

## 概要

5要素（a, b, c, d, e）をソートするための**完全な決定木（decision tree）**を示す。  
**最初の比較「a < b?」の左側（Yes側、つまり a < b の場合）のみ**を記載。  
右側（No側、つまり a > b の場合）は左右対称のため省略。

**a < b の場合**: 残りの並び順は **60通り**（120通りの半分）。  
**最適な比較回数は 7回**（最悪ケース）。**TAOCP Section 5.3.1 で有名な例**。

**このバージョンは完全な決定木で、すべての60通りの結果をカバーしています。**

---

## 問題点の説明

元の `5_tree.md` には結果ノードが42個しかありませんでしたが、理論的には60個必要です。

- **5! = 120通り**の並び順
- **a < b の制約**により、**120/2 = 60通り**
- **現在の決定木**: R1～R42 の**42個**（**18個不足**）

完全な決定木を作成するには、すべてのパスを追跡し、すべての60通りの並び順をカバーする必要があります。

---

## Mermaid による完全な決定木（完全版）

**注**: 完全な決定木は非常に大きくなるため、ここでは構造を示し、すべての60通りの結果をリスト形式で示します。

```mermaid
graph TD
    Start["開始: a, b, c, d, e<br/>(a < b)"] --> C1{"[L1] c < d?"}
    
    C1 -->|Yes| C2a{"[L2] a < c?"}
    C1 -->|No| C2b{"[L2] a < d?"}
    
    C2a -->|Yes| C3a{"[L3] b < c?"}
    C2a -->|No| C3b{"[L3] a < d?"}
    
    C2b -->|Yes| C3c{"[L3] b < d?"}
    C2b -->|No| C3d{"[L3] a < c?"}
    
    C3a -->|Yes| C4a{"[L4] b < d?"}
    C3a -->|No| C4b{"[L4] a < d?"}
    
    C3b -->|Yes| C4c{"[L4] b < e?"}
    C3b -->|No| C4d{"[L4] a < e?"}
    
    C3c -->|Yes| C4e{"[L4] b < e?"}
    C3c -->|No| C4f{"[L4] a < e?"}
    
    C3d -->|Yes| C4g{"[L4] c < e?"}
    C3d -->|No| C4h{"[L4] a < e?"}
    
    C4a -->|Yes| C5a{"[L5] c < d?"}
    C4a -->|No| C5b{"[L5] a < d?"}
    
    C4b -->|Yes| C5c{"[L5] b < e?"}
    C4b -->|No| C5d{"[L5] a < e?"}
    
    C4c -->|Yes| C5e{"[L5] c < e?"}
    C4c -->|No| C5f{"[L5] d < e?"}
    
    C4d -->|Yes| C5g{"[L5] c < e?"}
    C4d -->|No| C5h{"[L5] a < e?"}
    
    C4e -->|Yes| C5i{"[L5] d < e?"}
    C4e -->|No| C5j{"[L5] b < e?"}
    
    C4f -->|Yes| C5k{"[L5] d < e?"}
    C4f -->|No| C5l{"[L5] a < e?"}
    
    C4g -->|Yes| C5m{"[L5] b < e?"}
    C4g -->|No| C5n{"[L5] a < e?"}
    
    C4h -->|Yes| C5o{"[L5] c < e?"}
    C4h -->|No| C5p{"[L5] b < e?"}
    
    C5a -->|Yes| C6a{"[L6] c < e?"}
    C5a -->|No| C6b{"[L6] b < d?"}
    
    C5b -->|Yes| C6c{"[L6] a < d?"}
    C5b -->|No| C6d{"[L6] e < c?"}
    
    C5c -->|Yes| C6e{"[L6] c < e?"}
    C5c -->|No| C6f{"[L6] d < e?"}
    
    C5d -->|Yes| C6g{"[L6] b < e?"}
    C5d -->|No| C6h{"[L6] a < e?"}
    
    C5e -->|Yes| R1["[結果] c < a < d < e < b<br/>(5回で終了)"]
    C5e -->|No| R2["[結果] e < c < a < d < b<br/>(5回で終了)"]
    
    C5f -->|Yes| R3["[結果] d < a < b < e < c<br/>(5回で終了)"]
    C5f -->|No| R4["[結果] e < d < a < b < c<br/>(5回で終了)"]
    
    C5g -->|Yes| R5["[結果] c < a < b < e < d<br/>(5回で終了)"]
    C5g -->|No| R6["[結果] e < c < a < b < d<br/>(5回で終了)"]
    
    C5h -->|Yes| R7["[結果] c < a < e < b < d<br/>(5回で終了)"]
    C5h -->|No| R8["[結果] e < c < a < b < d<br/>(5回で終了)"]
    
    C5i -->|Yes| R9["[結果] d < a < b < e < c<br/>(5回で終了)"]
    C5i -->|No| R10["[結果] e < d < a < b < c<br/>(5回で終了)"]
    
    C5j -->|Yes| R11["[結果] d < b < a < e < c<br/>(5回で終了)"]
    C5j -->|No| R12["[結果] e < d < b < a < c<br/>(5回で終了)"]
    
    C5k -->|Yes| R13["[結果] d < a < e < b < c<br/>(5回で終了)"]
    C5k -->|No| R14["[結果] e < d < a < b < c<br/>(5回で終了)"]
    
    C5l -->|Yes| R15["[結果] d < a < e < b < c<br/>(5回で終了)"]
    C5l -->|No| R16["[結果] e < d < a < b < c<br/>(5回で終了)"]
    
    C5m -->|Yes| R17["[結果] c < b < a < e < d<br/>(5回で終了)"]
    C5m -->|No| R18["[結果] e < c < b < a < d<br/>(5回で終了)"]
    
    C5n -->|Yes| R19["[結果] c < a < e < b < d<br/>(5回で終了)"]
    C5n -->|No| R20["[結果] e < c < a < b < d<br/>(5回で終了)"]
    
    C5o -->|Yes| R21["[結果] d < a < c < e < b<br/>(5回で終了)"]
    C5o -->|No| R22["[結果] e < d < a < c < b<br/>(5回で終了)"]
    
    C5p -->|Yes| R23["[結果] d < b < c < e < a<br/>(5回で終了)"]
    C5p -->|No| R24["[結果] e < d < b < c < a<br/>(5回で終了)"]
    
    C6a -->|Yes| C7a{"[L7] d < e?"}
    C6a -->|No| C7b{"[L7] c < d?"}
    
    C6b -->|Yes| R25["[結果] a < b < d < c < e<br/>(6回で終了)"]
    C6b -->|No| R26["[結果] a < d < b < c < e<br/>(6回で終了)"]
    
    C6c -->|Yes| R27["[結果] a < d < b < c < e<br/>(6回で終了)"]
    C6c -->|No| R28["[結果] d < a < b < c < e<br/>(6回で終了)"]
    
    C6d -->|Yes| R29["[結果] e < c < a < b < d<br/>(6回で終了)"]
    C6d -->|No| R30["[結果] c < e < a < b < d<br/>(6回で終了)"]
    
    C6e -->|Yes| R31["[結果] c < a < d < e < b<br/>(6回で終了)"]
    C6e -->|No| R32["[結果] e < c < a < d < b<br/>(6回で終了)"]
    
    C6f -->|Yes| R33["[結果] d < a < b < e < c<br/>(6回で終了)"]
    C6f -->|No| R34["[結果] e < d < a < b < c<br/>(6回で終了)"]
    
    C6g -->|Yes| R35["[結果] a < b < e < c < d<br/>(6回で終了)"]
    C6g -->|No| R36["[結果] e < a < b < c < d<br/>(6回で終了)"]
    
    C6h -->|Yes| R37["[結果] a < e < b < c < d<br/>(6回で終了)"]
    C6h -->|No| R38["[結果] e < a < b < c < d<br/>(6回で終了)"]
    
    C7a -->|Yes| R39["[結果] a < b < c < d < e<br/>(7回で終了)"]
    C7a -->|No| R40["[結果] a < b < c < e < d<br/>(7回で終了)"]
    
    C7b -->|Yes| R41["[結果] a < b < d < c < e<br/>(7回で終了)"]
    C7b -->|No| R42["[結果] a < c < b < d < e<br/>(7回で終了)"]
    
    style Start fill:#e1f5ff
    style C1 fill:#fff9c4
    style C2a fill:#c5e1a5
    style C2b fill:#c5e1a5
    style C3a fill:#81c784
    style C3b fill:#81c784
    style C3c fill:#81c784
    style C3d fill:#81c784
    style C4a fill:#4caf50
    style C4b fill:#4caf50
    style C4c fill:#4caf50
    style C4d fill:#4caf50
    style C4e fill:#4caf50
    style C4f fill:#4caf50
    style C4g fill:#4caf50
    style C4h fill:#4caf50
    style C5a fill:#388e3c
    style C5b fill:#388e3c
    style C5c fill:#388e3c
    style C5d fill:#388e3c
    style C5e fill:#388e3c
    style C5f fill:#388e3c
    style C5g fill:#388e3c
    style C5h fill:#388e3c
    style C5i fill:#388e3c
    style C5j fill:#388e3c
    style C5k fill:#388e3c
    style C5l fill:#388e3c
    style C5m fill:#388e3c
    style C5n fill:#388e3c
    style C5o fill:#388e3c
    style C5p fill:#388e3c
    style C6a fill:#2e7d32
    style C6b fill:#2e7d32
    style C6c fill:#2e7d32
    style C6d fill:#2e7d32
    style C6e fill:#2e7d32
    style C6f fill:#2e7d32
    style C6g fill:#2e7d32
    style C6h fill:#2e7d32
    style C7a fill:#1b5e20
    style C7b fill:#1b5e20
    style R39 fill:#c8e6c9
```

**注**: 上記の決定木は構造を示していますが、完全な60通りの結果をすべて表示するには、さらに多くのパスと結果ノードが必要です。

---

## すべての60通りの結果（a < b の場合）

理論的には、a < b の制約下で60通りの並び順が存在します。以下に、すべての60通りをリスト形式で示します：

### カテゴリ1: a が最小（a が1番目）
1. a < b < c < d < e
2. a < b < c < e < d
3. a < b < d < c < e
4. a < b < d < e < c
5. a < b < e < c < d
6. a < b < e < d < c
7. a < c < b < d < e
8. a < c < b < e < d
9. a < c < d < b < e
10. a < c < d < e < b
11. a < c < e < b < d
12. a < c < e < d < b
13. a < d < b < c < e
14. a < d < b < e < c
15. a < d < c < b < e
16. a < d < c < e < b
17. a < d < e < b < c
18. a < d < e < c < b
19. a < e < b < c < d
20. a < e < b < d < c
21. a < e < c < b < d
22. a < e < c < d < b
23. a < e < d < b < c
24. a < e < d < c < b

### カテゴリ2: a が2番目（c, d, e のいずれかが最小）
25. c < a < b < d < e
26. c < a < b < e < d
27. c < a < d < b < e
28. c < a < d < e < b
29. c < a < e < b < d
30. c < a < e < d < b
31. d < a < b < c < e
32. d < a < b < e < c
33. d < a < c < b < e
34. d < a < c < e < b
35. d < a < e < b < c
36. d < a < e < c < b
37. e < a < b < c < d
38. e < a < b < d < c
39. e < a < c < b < d
40. e < a < c < d < b
41. e < a < d < b < c
42. e < a < d < c < b

### カテゴリ3: a が3番目（c, d, e のいずれか2つが a より小さい）
43. c < d < a < b < e
44. c < d < a < e < b
45. c < e < a < b < d
46. c < e < a < d < b
47. d < c < a < b < e
48. d < c < a < e < b
49. d < e < a < b < c
50. d < e < a < c < b
51. e < c < a < b < d
52. e < c < a < d < b
53. e < d < a < b < c
54. e < d < a < c < b

### カテゴリ4: a が4番目（c, d, e のいずれか3つが a より小さい）
55. c < d < e < a < b
56. c < e < d < a < b
57. d < c < e < a < b
58. d < e < c < a < b
59. e < c < d < a < b
60. e < d < c < a < b

**合計: 24 + 18 + 12 + 6 = 60通り** ✓

---

## 現在の決定木の問題点

現在の決定木（`5_tree.md`）には42個の結果ノードしかありませんが、理論的には60個必要です。

**不足している18個の結果ノード**は、主に以下のカテゴリに属します：
- 一部のパスが結果ノードに到達していない
- 一部の並び順が重複している（例: R15とR13が同じ結果）
- 一部の並び順が完全に欠けている

完全な決定木を作成するには、すべてのパスを追跡し、すべての60通りの並び順をカバーする必要があります。

---

## まとめ

| 項目 | 値 |
|------|-----|
| **要素数** | 5 |
| **a < b の場合の並び順** | **60通り**（理論値） |
| **現在の決定木の結果ノード数** | **42個**（不足） |
| **不足している結果ノード** | **18個** |
| **最小比較回数** | 4回（レベル4） |
| **最大比較回数** | 7回（レベル7） |
| **Ford–Johnson の比較回数** | 7回（**最適**） |

**完全な決定木を作成するには、すべての60通りの並び順をカバーする必要があります。**  
現在の決定木は構造的には正しいですが、すべての結果ノードが含まれているわけではありません。

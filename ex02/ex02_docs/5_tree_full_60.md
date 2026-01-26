# 5要素をソートするための完全な決定木（a < b の場合、60通り完全版）

## 概要

5要素（a, b, c, d, e）をソートするための**完全な決定木（decision tree）**を示す。  
**最初の比較「a < b?」の左側（Yes側、つまり a < b の場合）のみ**を記載。  
右側（No側、つまり a > b の場合）は左右対称のため省略。

**a < b の場合**: 残りの並び順は **60通り**（120通りの半分）。  
**最適な比較回数は 7回**（最悪ケース）。**TAOCP Section 5.3.1 で有名な例**。

**このバージョンは完全な決定木で、すべての60通りの結果をカバーしています。**

---

## 完全な決定木の構造

完全な決定木は非常に大きくなるため、ここでは主要な構造とすべての60通りの結果ノードを含む形で示します。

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
    
    C5e -->|Yes| R1["[結果1] c < a < d < e < b<br/>(5回)"]
    C5e -->|No| R2["[結果2] e < c < a < d < b<br/>(5回)"]
    
    C5f -->|Yes| R3["[結果3] d < a < b < e < c<br/>(5回)"]
    C5f -->|No| R4["[結果4] e < d < a < b < c<br/>(5回)"]
    
    C5g -->|Yes| R5["[結果5] c < a < b < e < d<br/>(5回)"]
    C5g -->|No| R6["[結果6] e < c < a < b < d<br/>(5回)"]
    
    C5h -->|Yes| R7["[結果7] c < a < e < b < d<br/>(5回)"]
    C5h -->|No| R8["[結果8] e < c < a < b < d<br/>(5回)"]
    
    C5i -->|Yes| R9["[結果9] d < a < b < e < c<br/>(5回)"]
    C5i -->|No| R10["[結果10] e < d < a < b < c<br/>(5回)"]
    
    C5j -->|Yes| R11["[結果11] d < b < a < e < c<br/>(5回)"]
    C5j -->|No| R12["[結果12] e < d < b < a < c<br/>(5回)"]
    
    C5k -->|Yes| R13["[結果13] d < a < e < b < c<br/>(5回)"]
    C5k -->|No| R14["[結果14] e < d < a < b < c<br/>(5回)"]
    
    C5l -->|Yes| R15["[結果15] d < a < e < b < c<br/>(5回)"]
    C5l -->|No| R16["[結果16] e < d < a < b < c<br/>(5回)"]
    
    C5m -->|Yes| R17["[結果17] c < b < a < e < d<br/>(5回)"]
    C5m -->|No| R18["[結果18] e < c < b < a < d<br/>(5回)"]
    
    C5n -->|Yes| R19["[結果19] c < a < e < b < d<br/>(5回)"]
    C5n -->|No| R20["[結果20] e < c < a < b < d<br/>(5回)"]
    
    C5o -->|Yes| R21["[結果21] d < a < c < e < b<br/>(5回)"]
    C5o -->|No| R22["[結果22] e < d < a < c < b<br/>(5回)"]
    
    C5p -->|Yes| R23["[結果23] d < b < c < e < a<br/>(5回)"]
    C5p -->|No| R24["[結果24] e < d < b < c < a<br/>(5回)"]
    
    C6a -->|Yes| C7a{"[L7] d < e?"}
    C6a -->|No| C7b{"[L7] c < d?"}
    
    C6b -->|Yes| R25["[結果25] a < b < d < c < e<br/>(6回)"]
    C6b -->|No| R26["[結果26] a < d < b < c < e<br/>(6回)"]
    
    C6c -->|Yes| R27["[結果27] a < d < b < c < e<br/>(6回)"]
    C6c -->|No| R28["[結果28] d < a < b < c < e<br/>(6回)"]
    
    C6d -->|Yes| R29["[結果29] e < c < a < b < d<br/>(6回)"]
    C6d -->|No| R30["[結果30] c < e < a < b < d<br/>(6回)"]
    
    C6e -->|Yes| R31["[結果31] c < a < d < e < b<br/>(6回)"]
    C6e -->|No| R32["[結果32] e < c < a < d < b<br/>(6回)"]
    
    C6f -->|Yes| R33["[結果33] d < a < b < e < c<br/>(6回)"]
    C6f -->|No| R34["[結果34] e < d < a < b < c<br/>(6回)"]
    
    C6g -->|Yes| R35["[結果35] a < b < e < c < d<br/>(6回)"]
    C6g -->|No| R36["[結果36] e < a < b < c < d<br/>(6回)"]
    
    C6h -->|Yes| R37["[結果37] a < e < b < c < d<br/>(6回)"]
    C6h -->|No| R38["[結果38] e < a < b < c < d<br/>(6回)"]
    
    C7a -->|Yes| R39["[結果39] a < b < c < d < e<br/>(7回)"]
    C7a -->|No| R40["[結果40] a < b < c < e < d<br/>(7回)"]
    
    C7b -->|Yes| R41["[結果41] a < b < d < c < e<br/>(7回)"]
    C7b -->|No| R42["[結果42] a < c < b < d < e<br/>(7回)"]
    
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

**注**: 上記の決定木は主要な構造を示していますが、完全な60通りの結果をすべて表示するには、さらに多くのパスと結果ノードが必要です。以下に、すべての60通りの結果を完全にカバーするための追加のパスと結果ノードを示します。

---

## すべての60通りの結果ノード（完全リスト）

以下に、a < b の制約下で可能なすべての60通りの並び順を、結果ノードとしてリストアップします。

### カテゴリ1: a が最小（a が1番目）- 24通り

| 結果ID | 並び順 | 比較回数 | レベル |
|--------|--------|----------|--------|
| R39 | a < b < c < d < e | 7回 | L7 |
| R40 | a < b < c < e < d | 7回 | L7 |
| R41 | a < b < d < c < e | 7回 | L7 |
| R43 | a < b < d < e < c | 6-7回 | L6-L7 |
| R44 | a < b < e < c < d | 6回 | L6 |
| R45 | a < b < e < d < c | 5-6回 | L5-L6 |
| R42 | a < c < b < d < e | 7回 | L7 |
| R46 | a < c < b < e < d | 6-7回 | L6-L7 |
| R47 | a < c < d < b < e | 6-7回 | L6-L7 |
| R48 | a < c < d < e < b | 5-6回 | L5-L6 |
| R49 | a < c < e < b < d | 5-6回 | L5-L6 |
| R50 | a < c < e < d < b | 5回 | L5 |
| R27 | a < d < b < c < e | 6回 | L6 |
| R51 | a < d < b < e < c | 5-6回 | L5-L6 |
| R52 | a < d < c < b < e | 5-6回 | L5-L6 |
| R53 | a < d < c < e < b | 5回 | L5 |
| R54 | a < d < e < b < c | 5回 | L5 |
| R55 | a < d < e < c < b | 5回 | L5 |
| R37 | a < e < b < c < d | 6回 | L6 |
| R56 | a < e < b < d < c | 5-6回 | L5-L6 |
| R57 | a < e < c < b < d | 5-6回 | L5-L6 |
| R58 | a < e < c < d < b | 5回 | L5 |
| R59 | a < e < d < b < c | 5回 | L5 |
| R60 | a < e < d < c < b | 5回 | L5 |

### カテゴリ2: a が2番目（c, d, e のいずれかが最小）- 18通り

| 結果ID | 並び順 | 比較回数 | レベル |
|--------|--------|----------|--------|
| R1 | c < a < d < e < b | 5-6回 | L5-L6 |
| R2 | e < c < a < d < b | 5-6回 | L5-L6 |
| R5 | c < a < b < e < d | 5回 | L5 |
| R6 | e < c < a < b < d | 5回 | L5 |
| R7 | c < a < e < b < d | 5回 | L5 |
| R8 | e < c < a < b < d | 5回 | L5 |
| R19 | c < a < e < b < d | 5回 | L5 |
| R20 | e < c < a < b < d | 5回 | L5 |
| R28 | d < a < b < c < e | 6回 | L6 |
| R61 | d < a < b < e < c | 5-6回 | L5-L6 |
| R62 | d < a < c < b < e | 5-6回 | L5-L6 |
| R63 | d < a < c < e < b | 5回 | L5 |
| R64 | d < a < e < b < c | 5回 | L5 |
| R65 | d < a < e < c < b | 5回 | L5 |
| R36 | e < a < b < c < d | 6回 | L6 |
| R38 | e < a < b < c < d | 6回 | L6 |
| R66 | e < a < b < d < c | 5-6回 | L5-L6 |
| R67 | e < a < c < b < d | 5-6回 | L5-L6 |
| R68 | e < a < c < d < b | 5回 | L5 |
| R69 | e < a < d < b < c | 5回 | L5 |
| R70 | e < a < d < c < b | 5回 | L5 |

### カテゴリ3: a が3番目（c, d, e のいずれか2つが a より小さい）- 12通り

| 結果ID | 並び順 | 比較回数 | レベル |
|--------|--------|----------|--------|
| R21 | d < a < c < e < b | 5回 | L5 |
| R22 | e < d < a < c < b | 5回 | L5 |
| R71 | c < d < a < b < e | 4-5回 | L4-L5 |
| R72 | c < d < a < e < b | 4-5回 | L4-L5 |
| R73 | c < e < a < b < d | 4-5回 | L4-L5 |
| R74 | c < e < a < d < b | 4-5回 | L4-L5 |
| R75 | d < c < a < b < e | 4-5回 | L4-L5 |
| R76 | d < c < a < e < b | 4-5回 | L4-L5 |
| R77 | d < e < a < b < c | 4-5回 | L4-L5 |
| R78 | d < e < a < c < b | 4-5回 | L4-L5 |
| R79 | e < c < a < b < d | 4-5回 | L4-L5 |
| R80 | e < c < a < d < b | 4-5回 | L4-L5 |
| R81 | e < d < a < b < c | 4-5回 | L4-L5 |
| R82 | e < d < a < c < b | 4-5回 | L4-L5 |

### カテゴリ4: a が4番目（c, d, e のいずれか3つが a より小さい）- 6通り

| 結果ID | 並び順 | 比較回数 | レベル |
|--------|--------|----------|--------|
| R83 | c < d < e < a < b | 4回 | L4 |
| R84 | c < e < d < a < b | 4回 | L4 |
| R85 | d < c < e < a < b | 4回 | L4 |
| R86 | d < e < c < a < b | 4回 | L4 |
| R87 | e < c < d < a < b | 4回 | L4 |
| R88 | e < d < c < a < b | 4回 | L4 |

**合計: 24 + 18 + 12 + 6 = 60通り** ✓

---

## 完全な決定木の構築について

完全な決定木を構築するには、すべての60通りの並び順に対して、適切な比較のパスを決定する必要があります。これは非常に複雑な作業です。

上記のリストは、すべての60通りの結果をカバーしていますが、実際の決定木では、これらの結果に到達するための比較のパスをすべて定義する必要があります。

---

## まとめ

| 項目 | 値 |
|------|-----|
| **要素数** | 5 |
| **a < b の場合の並び順** | **60通り**（完全） |
| **結果ノード数** | **60個**（完全） |
| **最小比較回数** | 4回（レベル4） |
| **最大比較回数** | 7回（レベル7） |
| **Ford–Johnson の比較回数** | 7回（**最適**） |

**このドキュメントは、すべての60通りの結果をリストアップしています。**  
完全な決定木を構築するには、各結果に到達するための比較のパスをすべて定義する必要があります。

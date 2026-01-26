# Ford-Johnsonソート（Merge Insertion）の特徴

## 概要

Ford-Johnsonソート（Merge Insertion）は、**比較回数を最小化するソートアルゴリズム**です。TAOCP Vol. 3, Section 5.3.1 "Minimum-Comparison Sorting" で詳しく説明されています。

## 一般的なマージソートとの違い

### 一般的なマージソート
- 配列を分割して、分割した部分を再帰的にソートし、その後マージする
- マージは通常、分割した部分を順番にマージする（2-way merge, 3-way mergeなど）

### Ford-Johnsonソート（Merge Insertion）
- **マージではなく、挿入（insertion）を基本とする**
- ペアリング → 再帰的ソート → **特定の順序での挿入**という流れ
- 挿入の順序を**ヤコブスタール数列（Jacobsthal sequence）**で制御する

## Ford-Johnsonソートのアルゴリズム（TAOCP準拠）

### ステップ1: ペアリングとペア内ソート
```
i) Make pairwise comparisons of ⌊n/2⌋ disjoint pairs of elements.
   (If n is odd, leave one element out.)
```
- n個の要素を⌊n/2⌋個のペアに分割
- 各ペア内で比較し、大きい方を `aᵢ`、小さい方を `bᵢ` とする

### ステップ2: 大きい方の要素を再帰的にソート
```
ii) Sort the ⌊n/2⌋ larger numbers, found in step (i), by merge insertion.
```
- 各ペアの大きい方（`a₁, a₂, ..., a⌊n/2⌋`）を再帰的にFord-Johnsonソートでソート
- これにより、`a₁ ≤ a₂ ≤ ... ≤ a⌊n/2⌋` が保証される

### ステップ3: Main ChainとPending Elementsの形成
```
iii) Name the elements a₁, a₂, …, a⌊n/2⌋, b₁, b₂, ..., b⌊n/2⌋
     where a₁ ≤ a₂ ≤ … ≤ a⌊n/2⌋ and bᵢ ≤ aᵢ for 1 ≤ i ≤ ⌊n/2⌋;
     call b₁ and the a's the "main chain."
```
- **Main Chain**: `b₁` と全ての `aᵢ` からなるソート済みの列
- **Pending Elements**: 残りの `b₂, b₃, ..., b⌊n/2⌋`（と、奇数要素がある場合はそれ）

### ステップ4: Pending Elementsの挿入（**ヤコブスタール数列による順序制御**）
```
Insert the remaining b's into the main chain, using binary insertion,
in the following order: b₃, b₂; b₅, b₄; b₁₁, b₁₀, ..., b₆; ...
```
- **ヤコブスタール数列**で定義される順序で挿入
- 各 `bᵢ` を対応する `aᵢ` の位置を上限として二分探索で挿入

## ヤコブスタール数列の役割

### ヤコブスタール数列の定義
- **漸化式**: `J(n) = J(n-1) + 2J(n-2)` （`J(0) = 0`, `J(1) = 1`）
- **一般項**: `J(n) = (2ⁿ - (-1)ⁿ) / 3`
- **数列**: `0, 1, 1, 3, 5, 11, 21, 43, 85, 171, 341, ...`

### 挿入順序の生成
TAOCPでは、`t₁ = 1, t₂ = 3, t₃ = 5, t₄ = 11, ...` という数列（実質的にヤコブスタール数列）を使って、挿入順序を決定します。

**挿入順序の例**:
- `b₁` → 先頭に挿入（既にmain chainに含まれる）
- `b₃, b₂` → 3番目のグループ（降順: `b₃, b₂`）
- `b₅, b₄` → 5番目のグループ（降順: `b₅, b₄`）
- `b₁₁, b₁₀, b₉, b₈, b₇, b₆` → 11番目のグループ（降順）

この順序により、各 `bᵢ` を挿入する際の比較回数を最小化できます。

## 一般的なマージソートとの本質的な違い

### ❌ 誤解: 「マージする順番をヤコブスタール数列で調整するだけ」

Ford-Johnsonソートは**マージソートではない**ため、この理解は不正確です。

### ✅ 正しい理解

1. **根本的なアプローチの違い**
   - **マージソート**: 分割統治法で、分割した部分をマージする
   - **Ford-Johnsonソート**: ペアリング → 再帰的ソート → **挿入**という流れ

2. **ヤコブスタール数列の役割**
   - マージの順序ではなく、**pending elementsをmain chainに挿入する順序**を制御
   - この順序により、比較回数を理論的に最小化できる

3. **その他の特徴**
   - ペアリングによる初期比較の最適化
   - 各 `bᵢ` が対応する `aᵢ` の位置を上限として二分探索を行う
   - 再帰的な構造（大きい方の要素を再帰的にソート）

## まとめ

Ford-Johnsonソートを特徴付ける要素：

1. ✅ **ヤコブスタール数列による挿入順序の制御**（最も特徴的）
2. ✅ **ペアリングとペア内ソート**による初期比較の最適化
3. ✅ **Main ChainとPending Elementsの概念**
4. ✅ **対応する `aᵢ` の位置を上限とした二分探索**
5. ✅ **再帰的な構造**

**結論**: ヤコブスタール数列による挿入順序の制御は、Ford-Johnsonソートの**最も特徴的な要素**ですが、それだけではなく、ペアリング、再帰的構造、上限付き二分探索など、複数の要素が組み合わさって比較回数を最小化しています。

## 参考文献

- **TAOCP Vol. 3, Section 5.3.1 "Minimum-Comparison Sorting"** (pp. 184-191)
- **OEIS A001045**: [Jacobsthal numbers](https://oeis.org/A001045)
- Ford, L. R., & Johnson, S. M. (1959). A tournament problem. *The American Mathematical Monthly*, 66(5), 387-389.

# Exercise 02: PmergeMe と TAOCP Vol 3 参考文献の分析

## 1. 概要

**CPP09 Exercise 02: PmergeMe** は、**Ford–Johnson アルゴリズム（merge-insertion sort）** を実装し、2種類の STL コンテナ（`std::vector` と `std::deque`）でソートを行い、それぞれの処理時間を表示する課題です。

参考文献として指定されている **The Art of Computer Programming, Volume 3: Sorting and Searching**（180ページ以降）のうち、本課題に直接関係するのは **Section 5.3.1 "Minimum-Comparison Sorting"** です。ここで merge-insertion（Ford–Johnson）が詳しく説明されています。

---

## 2. 推奨するページ範囲

### 2.1 結論

| 項目 | 範囲 |
|------|------|
| **最小限** | **180ページ ～ 約205ページ**（Section 5.3.1 の本文が終わるまで） |
| **推奨** | **180ページ ～ 約215ページ**（Section 5.3.1 本文 ＋ 関連する演習・補足まで） |

- **開始**: ご指定の **180ページ** からで問題ありません。Section 5.3.1 の冒頭付近に相当します。
- **終了**: **Section 5.3.1 の終わり**まで。直後の **Section 5.3.2 "Minimum-Comparison Merging"** が始まる手前で切っておけば十分です。
- 版（1st / 2nd / 日本語版など）によりページ番号が多少ずれるため、**「180ページ以降」と「5.3.1 の終わり」**の両方を基準にすると安全です。

### 2.2 根拠

- 180ページ付近: Section 5.3 "Optimum Sorting" および 5.3.1 "Minimum-Comparison Sorting" の開始付近。
- **184ページ**: merge-insertion の比較回数の表が言及される（例: 21要素で最大66比較など）。
- 5.3.1 では、アルゴリズムの説明・定理・表・図・演習が続き、通常 15～30 ページ程度。
- 5.3.2 以降は「マージの比較回数」など別トピックのため、PmergeMe の実装には **5.3.1 に集中** すれば足ります。

---

## 3. 理解しておくべき内容（優先度順）

ex02 を正しく実装するために、次の内容を TAOCP 該当箇所と照らして理解しておくことを推奨します。

### 3.1 アルゴリズムの3ステップ（必須）

1. **ペアの作成とペア内ソート**
   - 要素をペアにし、各ペア内で比較して大小関係を決める。
   - 奇数個のときは1つ余る。

2. **Main chain と Pend の形成**
   - 各ペアの**大きい方**を **main chain**（a₁, a₂, …）、**小さい方**を **pend**（b₁, b₂, …）とする。
   - main chain を **再帰的に** merge-insertion でソートする（ここが「merge」の部分）。
   - 各 bₖ と aₖ の対応関係は保ったままにする。

3. **Pend の挿入（Jacobsthal 順）**
   - pend を **Jacobsthal 数に基づく決まった順序** で main chain に挿入する。
   - 代表的な挿入順: **b₁, b₃, b₂, b₅, b₄, b₁₁, b₁₀, b₉, b₈, b₇, b₆, …**
   - 各挿入は **二分探索** で位置を決める（「insertion」の部分）。

### 3.2 Jacobsthal 数列（必須）

- 漸化式: `J₀ = 0`, `J₁ = 1`, `Jₙ = Jₙ₋₁ + 2Jₙ₋₂`
- 得られる数列: **1, 3, 5, 11, 21, 43, …**
- 閉じた形: `Jₙ = (2ⁿ⁺¹ + (−1)ⁿ) / 3`
- この数列が、**「どの pend をどのタイミングで挿入するか」** の順序を決めるのに使われる。  
  → 探索幅を「2ᵏ − 1」の形にしやすくし、二分探索の比較回数を抑えるため。

### 3.3 比較回数と最適性（推奨）

- n が小さいとき、merge-insertion は **比較回数がほぼ最適** であることが知られている。
- 例: n = 5 のとき **7回比較** でソート可能（Knuth の 5.3.1 でも触れられる）。
- 184ページ付近の **比較回数の表** を見ておくと、実装の検証やデバッグに役立ちます。

### 3.4 その他

- **Binary search による挿入**: 各 pend を挿入する際、すでにソートされた main chain に対して二分探索で挿入位置を決める。
- **再帰のベースケース**: 要素数が十分小さいとき（例: n ≤ 2 や n ≤ 3）は、直接比較してソートする。

---

## 4. TAOCP で重点的に読むとよい箇所

- **5.3.1 の導入**: merge-insertion のアイデアと、通常の merge sort との違い。
- **アルゴリズムの形式的記述**: 本文中の手順・擬似コード。
- **比較回数の解析**: 定理と表（184ページ付近など）。
- **Jacobsthal 数と挿入順序**: なぜその順で挿入するのかの説明。
- **小さい n の例**（n = 5 など）: 図や具体例は実装のイメージづくりに有効。

---

## 5. 現在の実装について（参考）

`PmergeMe.cpp` は現状、**通常の merge sort ＋ 閾値以下の部分への insertion sort** になっており、**Ford–Johnson（merge-insertion）そのものではありません**。

課題が求めるのは **Ford–Johnson** であるため、以下が必要になります。

- ペア化 → main chain / pend の分離
- main chain の再帰的 merge-insertion ソート
- **Jacobsthal 順** での pend の二分探索挿入

TAOCP 5.3.1 の該当ページを読みながら、上記の流れに合わせてアルゴリズムを書き換える必要があります。

---

## 6. 補足・注意

- **版による差異**: 1st / 2nd / 日本語版でページがずれることがあります。**節番号（5.3.1）** を主な目印にするとよいです。
- **5.3.2 以降**: 「Minimum-Comparison Merging」などは **マージ** に特化した話題で、PmergeMe の **ソート** 部分とは別です。まずは 5.3.1 に集中して大丈夫です。
- **オンライン資料**:  
  - [Ford–Johnson Algorithm: Human Explanation & Visualisation](https://dev.to/emuminov/human-explanation-and-step-by-step-visualisation-of-the-ford-johnson-algorithm-5g91)  
  - [MMIX Supplement, Section 5.3.1](https://mmix.cs.hm.edu/supplement/5.3.1/index.html)  
  などが、TAOCP とあわせて読むと理解の助けになります。

---

## 7. まとめ

| 項目 | 内容 |
|------|------|
| **参考文献** | TAOCP Vol 3, 180ページ以降 |
| **該当節** | **Section 5.3.1 "Minimum-Comparison Sorting"** |
| **推奨ページ** | **約 180 ～ 215**（5.3.1 本文＋関連演習まで） |
| **必須の理解** | 3ステップ、main chain / pend、Jacobsthal 順、二分探索挿入 |
| **実装のポイント** | 通常の merge sort ではなく、**Ford–Johnson merge-insertion** を実装する |

不明な点や、特定のページ・定理について深く知りたい部分があれば、その旨を伝えてもらえれば、その範囲に絞って補足できます。

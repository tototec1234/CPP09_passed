# 推奨案1の課題ドキュメント適合性検証

## 検証対象
推奨案1（関数分割）をVector版とDeque版の両方に適用する場合の適合性

## 確認したドキュメント
1. `CPP09/CPP09.txt` - 一般的なルール
2. `CPP09/ex02/ex02_docs/CPP09_02.txt` - ex02の具体的な要件
3. `CPP09/General rules.txt` - 一般的なルール

## 重要な要件の抽出

### 1. ex02の要件（CPP09_02.txt）

#### 必須要件
- ✅ **"You must use at least two different containers"** 
  - VectorとDequeを使用 → 適合

- ✅ **"It is strongly advised to implement your algorithm for each container and thus to avoid using a generic function."**
  - **解釈**: これは**ソートアルゴリズム**（Ford-Johnsonアルゴリズム）についての推奨事項
  - **推奨案1の対応**: 
    - Vector用: `fordJohnsonSortVector` + ヘルパーメソッド（`createPairsAndSortVector`, `sortPairsByLargerElementsVector`, など）
    - Deque用: `fordJohnsonSortDeque` + ヘルパーメソッド（`createPairsAndSortDeque`, `sortPairsByLargerElementsDeque`, など）
    - **各コンテナ用に完全に個別実装** → ✅ **適合**

#### 出力要件
- 出力形式の指定 → ヘルパーメソッドの分割には影響なし → ✅ **適合**

### 2. 一般的なルール（CPP09.txt / General rules.txt）

#### 禁止事項

- ✅ **"Any function implementation put in a header file (except for function templates) means 0 to the exercise."**
  - **推奨案1の対応**: 
    - ヘッダーファイル（`PmergeMe.hpp`）には**宣言のみ**を記述
    - 実装はすべて`.cpp`ファイル（`PmergeMe.cpp`）に記述
    - テンプレート関数（`printContainer`）は既にヘッダーに実装があるが、これは例外として許可されている
    - → ✅ **適合**

- ✅ **"friend keywords are forbidden"**
  - 推奨案1では`friend`キーワードを使用しない
  - プライベートメソッドとして分割するだけ
  - → ✅ **適合**

- ✅ **"using namespace <ns_name> is forbidden"**
  - 推奨案1では`using namespace`を使用しない
  - → ✅ **適合**

- ✅ **"C++11 (and derived forms) and Boost libraries are forbidden"**
  - 推奨案1はC++98互換のコードのみを使用
  - → ✅ **適合**

#### 必須要件

- ✅ **"Your classes must be designed in the Orthodox Canonical Form"**
  - 推奨案1は既存のクラス構造を変更せず、プライベートメソッドを追加するだけ
  - Orthodox Canonical Formに影響なし
  - → ✅ **適合**

- ✅ **"You can add some additional files if you need to (i.e., to split your code)."**
  - 推奨案1は既存のファイル内で関数を分割するだけ
  - 追加ファイルは不要（必要に応じて追加可能）
  - → ✅ **適合**

### 3. コード構造に関する要件

#### ファイル構成要件
- ✅ **"Files to turn in: Makefile, main.cpp, PmergeMe.{cpp, hpp}"**
  - 推奨案1は既存のファイル構成を維持
  - 追加ファイルは不要
  - → ✅ **適合**

#### コンパイル要件
- ✅ **"-Wall -Wextra -Werror -std=c++98"**
  - 推奨案1はC++98互換のコードのみを使用
  - コンパイルエラーは発生しない想定
  - → ✅ **適合**

## 推奨案1の実装詳細

### Vector版の分割
```cpp
// プライベートメソッド（PmergeMe.hppに宣言、PmergeMe.cppに実装）
private:
    // Vector用ヘルパーメソッド
    std::vector<IntPair> createPairsAndSortVector(const std::vector<int>& vec);
    void sortPairsByLargerElementsVector(std::vector<IntPair>& pairs);
    std::pair<std::vector<int>, std::vector<int> > buildMainChainAndPendingVector(
        const std::vector<IntPair>& pairs, int odd_element, bool has_odd_element);
    std::vector<size_t> generateInsertionOrderVector(size_t pending_size);
    void insertPendingElementsVector(
        std::vector<int>& main_chain,
        const std::vector<int>& pending_elements,
        const std::vector<size_t>& insertion_order,
        std::vector<size_t>& a_positions,
        const std::vector<IntPair>& pairs);
```

### Deque版の分割
```cpp
// プライベートメソッド（PmergeMe.hppに宣言、PmergeMe.cppに実装）
private:
    // Deque用ヘルパーメソッド
    std::deque<IntPair> createPairsAndSortDeque(const std::deque<int>& deq);
    void sortPairsByLargerElementsDeque(std::deque<IntPair>& pairs);
    std::pair<std::deque<int>, std::deque<int> > buildMainChainAndPendingDeque(
        const std::deque<IntPair>& pairs, int odd_element, bool has_odd_element);
    std::deque<size_t> generateInsertionOrderDeque(size_t pending_size);
    void insertPendingElementsDeque(
        std::deque<int>& main_chain,
        const std::deque<int>& pending_elements,
        const std::deque<size_t>& insertion_order,
        std::deque<size_t>& a_positions,
        const std::deque<IntPair>& pairs);
```

## 重要な確認ポイント

### ✅ 1. "avoid using a generic function" への対応

**要件の解釈**:
- 課題書の「avoid using a generic function」は**ソートアルゴリズム**（Ford-Johnsonアルゴリズム）についての推奨事項
- 各コンテナ用に個別実装することが推奨されている

**推奨案1の対応**:
- Vector版とDeque版で**完全に別々の関数**を実装
- テンプレート関数は使用しない
- 各コンテナの特性（`std::vector` vs `std::deque`）に応じた実装
- → ✅ **完全に適合**

### ✅ 2. ヘッダーファイルへの実装配置

**要件**: ヘッダーファイルに実装を書くことは禁止（テンプレート関数を除く）

**推奨案1の対応**:
- すべてのヘルパーメソッドの**宣言**を`PmergeMe.hpp`の`private:`セクションに追加
- すべてのヘルパーメソッドの**実装**を`PmergeMe.cpp`に記述
- → ✅ **完全に適合**

### ✅ 3. コードの分割と可読性

**要件**: "write clean and readable code"

**推奨案1の効果**:
- 長い関数を適切なサイズ（15-30行）に分割
- 各関数が単一責任を持つ
- 可読性と保守性が向上
- → ✅ **要件を満たし、さらに改善**

## 結論

### ✅ 推奨案1はすべての要件に適合しています

1. **ex02の要件**: 
   - ✅ 各コンテナ用に個別実装（Vector版とDeque版で完全に別々の関数）
   - ✅ ジェネリック関数を使用しない

2. **一般的なルール**:
   - ✅ ヘッダーファイルに実装を書かない（宣言のみ）
   - ✅ `friend`キーワードを使用しない
   - ✅ C++98互換
   - ✅ Orthodox Canonical Formを維持

3. **コード品質**:
   - ✅ 可読性と保守性の向上
   - ✅ 単一責任の原則に従う

## 推奨事項

推奨案1をVector版とDeque版の両方に適用することを**推奨**します。

### 実装時の注意点

1. **ヘッダーファイルへの追加**:
   - `PmergeMe.hpp`の`private:`セクションに、Vector版とDeque版のヘルパーメソッドの宣言を追加
   - コメントで「Vector用ヘルパーメソッド」「Deque用ヘルパーメソッド」と明記

2. **実装ファイルへの追加**:
   - `PmergeMe.cpp`に、すべてのヘルパーメソッドの実装を追加
   - 適切なコメントセクションで整理

3. **一貫性の維持**:
   - Vector版とDeque版で同じ構造を維持
   - 関数名の命名規則を統一（`Vector`/`Deque`の接尾辞）

4. **テスト**:
   - リファクタリング後も同じ動作を確認
   - 3000要素のテストケースで検証

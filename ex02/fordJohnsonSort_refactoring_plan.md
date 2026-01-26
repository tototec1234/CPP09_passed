# fordJohnsonSortVector 関数のリファクタリング案

## 現状の問題点
- `fordJohnsonSortVector`関数が約150行と長すぎる
- 複数の処理ステップが1つの関数に集約されている
- 可読性と保守性の向上が必要

## 関数の構造分析

現在の`fordJohnsonSortVector`関数は以下のステップで構成されています：

1. **サイズチェック** (67-69行目)
2. **ステップ1: ペアリングとペア内ソート** (71-97行目)
   - 奇数要素の処理
   - ペアの作成とペア内ソート
3. **ステップ2: 大きい方の要素を再帰的にソート** (99-119行目)
   - larger_elementsの抽出
   - 再帰呼び出し
   - ソートされたペアの再構築
4. **ステップ3: メインチェーンと保留要素のリストを作成** (121-134行目)
   - main_chainとpending_elementsの構築
5. **ステップ4: 最適な順番での挿入** (136-213行目)
   - 最初の要素の挿入
   - a_positionsの初期化
   - Jacobsthal数列の生成
   - insertion_orderの生成
   - 実際の挿入処理

## リファクタリング案

### 案1: ステップごとに分割（推奨）

各ステップを独立したプライベートメソッドに分割します。

#### 新しいプライベートメソッド

1. **`createPairsAndSortVector`**
   - 役割: ステップ1の処理（ペアリングとペア内ソート）
   - 引数: `const std::vector<int>& vec, int& odd_element, bool& has_odd_element`
   - 戻り値: `std::vector<IntPair>`
   - 行数: 約25行

2. **`sortPairsByLargerElementsVector`**
   - 役割: ステップ2の処理（大きい方の要素を再帰的にソート）
   - 引数: `std::vector<IntPair>& pairs`
   - 戻り値: `void`
   - 行数: 約20行

3. **`buildMainChainAndPendingVector`**
   - 役割: ステップ3の処理（メインチェーンと保留要素のリストを作成）
   - 引数: `const std::vector<IntPair>& pairs, int odd_element, bool has_odd_element`
   - 戻り値: `std::pair<std::vector<int>, std::vector<int>>` (main_chain, pending_elements)
   - 行数: 約15行

4. **`generateInsertionOrderVector`**
   - 役割: ステップ4の一部（挿入順序の生成）
   - 引数: `size_t pending_size`
   - 戻り値: `std::vector<size_t>`
   - 行数: 約30行

5. **`insertPendingElementsVector`**
   - 役割: ステップ4の一部（実際の挿入処理）
   - 引数: `std::vector<int>& main_chain, const std::vector<int>& pending_elements, const std::vector<size_t>& insertion_order, const std::vector<IntPair>& pairs`
   - 戻り値: `void`
   - 行数: 約25行

#### リファクタリング後の`fordJohnsonSortVector`

```cpp
void PmergeMe::fordJohnsonSortVector(std::vector<int>& vec){
	if (vec.size() < 2)
		return;

	// ステップ1: ペアリングとペア内ソート
	int odd_element = -1;
	bool has_odd_element = (vec.size() % 2 != 0);
	if (has_odd_element)
	{
		odd_element = vec.back();
		vec.pop_back();
	}
	std::vector<IntPair> pairs = createPairsAndSortVector(vec, odd_element, has_odd_element);

	// ステップ2: 大きい方の要素を再帰的にソート
	sortPairsByLargerElementsVector(pairs);

	// ステップ3: メインチェーンと保留要素のリストを作成
	std::pair<std::vector<int>, std::vector<int>> chain_and_pending = 
		buildMainChainAndPendingVector(pairs, odd_element, has_odd_element);
	std::vector<int>& main_chain = chain_and_pending.first;
	std::vector<int>& pending_elements = chain_and_pending.second;

	// ステップ4: 最適な順番での挿入
	if (!pending_elements.empty())
		main_chain.insert(main_chain.begin(), pending_elements[0]);

	std::vector<size_t> a_positions;
	for (size_t i = 0; i < pairs.size(); ++i)
		a_positions.push_back(i + 1);

	std::vector<size_t> insertion_order = generateInsertionOrderVector(pending_elements.size());
	insertPendingElementsVector(main_chain, pending_elements, insertion_order, a_positions, pairs);
	
	vec = main_chain;
}
```

### 案2: より細かく分割

案1をさらに細分化します。

#### 追加の分割候補

- `extractOddElementVector`: 奇数要素の抽出処理
- `compareAndCreatePairVector`: ペアの比較と作成
- `extractLargerElementsVector`: larger_elementsの抽出
- `reconstructSortedPairsVector`: ソートされたペアの再構築
- `initializeAPositionsVector`: a_positionsの初期化

**メリット**: 各関数がより単一責任になる
**デメリット**: 関数数が増えすぎて、かえって複雑になる可能性

### 案3: 構造体を使用したデータの受け渡し

中間データを構造体で管理します。

```cpp
struct FordJohnsonStateVector {
	std::vector<IntPair> pairs;
	std::vector<int> main_chain;
	std::vector<int> pending_elements;
	std::vector<size_t> a_positions;
	std::vector<size_t> insertion_order;
	int odd_element;
	bool has_odd_element;
};
```

**メリット**: 引数の数が減る
**デメリット**: 構造体の定義が必要で、C++98では初期化がやや煩雑

## 推奨案

**案1を推奨**します。理由：

1. **適切な粒度**: 各関数が適度なサイズ（15-30行）で、理解しやすい
2. **単一責任の原則**: 各関数が明確な役割を持つ
3. **テスト容易性**: 各ステップを個別にテストできる
4. **保守性**: 将来的な変更が容易
5. **C++98互換**: 特別な機能を使わず、標準的な実装

## 実装時の注意点

1. **プライベートメソッドの宣言**: `PmergeMe.hpp`のprivateセクションに追加
2. **Deque版との一貫性**: `fordJohnsonSortDeque`も同様に分割することを検討
3. **比較カウント**: `_comparisonCountVector`の更新箇所を適切に維持
4. **コメント**: 各関数の役割を明確にコメントで説明

## ヘッダーファイルへの追加例

```cpp
private:
	// Ford-Johnson Algorithm - Vector (Helper Methods)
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

## 次のステップ

1. 案1に基づいて実装
2. コンパイルと動作確認
3. `fordJohnsonSortDeque`にも同様の分割を適用（オプション）

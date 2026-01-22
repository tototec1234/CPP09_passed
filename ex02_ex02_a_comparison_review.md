# Exercise 02: PmergeMe 実装比較分析レビュー (ex02 vs ex02_a)

## 概要

本ドキュメントは、42課題 CPP09 Exercise 02: PmergeMe の2つの実装を比較分析したレビューです。

- **実装A**: `ex02/` - シンプルな構造のFord-Johnson実装
- **実装B**: `ex02_a/` - 詳細なコメントと構造化されたFord-Johnson実装

---

## 1. 要件確認

### 課題の要件（CPP09.pdf に基づく）

1. **Ford-Johnson アルゴリズム（merge-insertion sort）** を実装すること
2. `std::vector` と `std::deque` の2つのコンテナでソートを実行
3. それぞれの処理時間を表示
4. 入力の検証（正の整数、重複なし）
5. 少なくとも3000個の整数を処理可能

### Ford-Johnson アルゴリズムの特徴

- **ペアリング**: 要素をペアにし、各ペア内で比較
- **Main chain / Pend の分離**: 大きい方を main chain、小さい方を pend とする
- **再帰的ソート**: main chain を再帰的に Ford-Johnson でソート
- **Jacobsthal 順での挿入**: pend を Jacobsthal 数列に基づく順序で二分探索挿入

---

## 2. 実装比較

### 2.1 アルゴリズムの実装

| 項目 | 実装A (ex02/) | 実装B (ex02_a/) |
|------|---------------|-----------------|
| **アルゴリズム** | ✅ Ford-Johnson (merge-insertion) | ✅ Ford-Johnson (merge-insertion) |
| **ペアリング** | ✅ 実装済み | ✅ 実装済み |
| **Main chain / Pend** | ✅ 実装済み | ✅ 実装済み |
| **Jacobsthal 数列** | ✅ 実装済み | ✅ 実装済み |
| **二分探索挿入** | ✅ `std::lower_bound` 使用 | ✅ 独自実装の `binarySearchInsertionPoint` |
| **要件適合性** | ✅ **要件を満たしている** | ✅ **要件を満たしている** |

#### 実装Aのアルゴリズム実装

```88:159:ex02/PmergeMe.cpp
void PmergeMe::SortVector(std::vector<ElementType>& arr)
{
    if (arr.size() <= 1)
		return;
    std::vector<std::pair<ElementType, ElementType> > pairs;
    bool hasStraggler = false;
    ElementType straggler;
    if (arr.size() % 2 != 0)
	{
        straggler = arr.back();
        hasStraggler = true;
        arr.pop_back();
    }
    std::vector<ElementType> mainChain;
    for (size_t i = 0; i < arr.size(); i += 2)
	{
        if (arr[i] > arr[i + 1])
		{
            pairs.push_back(std::make_pair(arr[i], arr[i + 1]));
            mainChain.push_back(arr[i]);
        } else {
            pairs.push_back(std::make_pair(arr[i + 1], arr[i]));
            mainChain.push_back(arr[i + 1]);
        }
    }
    SortVector(mainChain);
    std::vector<ElementType> pending;
    for (size_t i = 0; i < mainChain.size(); i++)
	{
        for (size_t j = 0; j < pairs.size(); j++)
		{
            if (pairs[j].first == mainChain[i])
			{
                pending.push_back(pairs[j].second);
                break;
            }
        }
    }
    mainChain.insert(mainChain.begin(), pending[0]);
    size_t addedCount = 1;
    std::vector<size_t> jacobsthal;
    jacobsthal.push_back(1);
    jacobsthal.push_back(3);
    for (size_t i = 2; ; i++)
	{
        size_t nextJ = jacobsthal[i - 1] + 2 * jacobsthal[i - 2];
        jacobsthal.push_back(nextJ);
        if (nextJ >= pending.size())
			break;
    }
    size_t lastIndex = 0;
    for (size_t i = 1; i < jacobsthal.size(); i++)
	{
        size_t index = jacobsthal[i] - 1;
        if (index >= pending.size())
			index = pending.size() - 1;
        for (size_t j = index; j > lastIndex; j--)
		{
            ElementType loser = pending[j];
            std::vector<ElementType>::iterator pos = std::lower_bound(mainChain.begin(), mainChain.begin() + j + addedCount, loser);
            mainChain.insert(pos, loser);
            addedCount++;
        }
        lastIndex = index;
    }
    if (hasStraggler)
	{
        std::vector<ElementType>::iterator pos = std::lower_bound(mainChain.begin(), mainChain.end(), straggler);
        mainChain.insert(pos, straggler);
    }
    arr = mainChain;
}
```

**特徴:**
- `std::lower_bound` を直接使用（標準ライブラリに依存）
- シンプルで読みやすい実装
- Jacobsthal数列の生成がインライン

#### 実装Bのアルゴリズム実装

```191:332:ex02_a/srcs/PmergeMe.cpp
void PmergeMe::fordJohnsonSort_Vector(std::vector<int>& vec)
{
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

    std::vector<IntPair> pairs;
    for (size_t i = 0; i < vec.size(); i += 2)
    {
        IntPair p;
        
        _comparison_count_vector++;
        if (vec[i] > vec[i+1])
        {
            p.first = vec[i];
            p.second = vec[i+1];
        }
        else
        {
            p.first = vec[i+1];
            p.second = vec[i];
        }
        pairs.push_back(p);
    }

    // ステップ2: 大きい方の要素を再帰的にソート
    std::vector<int> larger_elements;
    for (size_t i = 0; i < pairs.size(); ++i)
        larger_elements.push_back(pairs[i].first);

    fordJohnsonSort_Vector(larger_elements);

    std::vector<IntPair> sorted_pairs;
    for (size_t i = 0; i < larger_elements.size(); ++i)
    {
        for (size_t j = 0; j < pairs.size(); ++j)
        {
            if (pairs[j].first == larger_elements[i])
            {
                sorted_pairs.push_back(pairs[j]);
                pairs[j].first = -1;
                break;
            }
        }
    }
    pairs = sorted_pairs;

    // ステップ3: メインチェーンと保留要素のリストを作成
    std::vector<int> main_chain;
    std::vector<int> pending_elements;
    main_chain.reserve(vec.size() + 1);
    pending_elements.reserve(pairs.size() + 1);

    for (size_t i = 0; i < pairs.size(); ++i)
    {
        main_chain.push_back(pairs[i].first);
        pending_elements.push_back(pairs[i].second);
    }
    
    if (has_odd_element)
        pending_elements.push_back(odd_element);

    // ステップ4: 最適な順番での挿入
    if (!pending_elements.empty())
        main_chain.insert(main_chain.begin(), pending_elements[0]);

    std::vector<size_t> a_positions;
    for (size_t i = 0; i < pairs.size(); ++i)
        a_positions.push_back(i + 1);

    std::vector<int> jacob_seq = generateJacobsthalSequence_Vector(pending_elements.size());

    std::vector<size_t> insertion_order;

    for (size_t k = 1; k < jacob_seq.size(); ++k)
    {
        int start = jacob_seq[k - 1];
        int end = jacob_seq[k];
        
        if (end > static_cast<int>(pending_elements.size()))
            end = pending_elements.size();
        
        for (int i = end; i > start; --i)
            insertion_order.push_back(i - 1);
    }

    if (!jacob_seq.empty())
    {
        int last_jacob = jacob_seq.back();
        if (last_jacob < static_cast<int>(pending_elements.size()))
        {
            // 降順で追加（10, 9, 8, 7, 6, 5 ...の順番）
            for (int i = static_cast<int>(pending_elements.size()) - 1; i >= last_jacob; --i)
                insertion_order.push_back(i);
        }
    }

    for (size_t idx = 0; idx < insertion_order.size(); ++idx)
    {
        size_t b_index = insertion_order[idx];
        if (b_index == 0)
        {
            continue;
        }
        int value_to_insert = pending_elements[b_index];
        size_t upper_bound_pos = a_positions[b_index - 1];
        size_t insert_index = binarySearchInsertionPoint_Vector(main_chain, value_to_insert, upper_bound_pos + 1);
        
        main_chain.insert(main_chain.begin() + insert_index, value_to_insert);
        
        for (size_t i = 0; i < a_positions.size(); ++i)
        {
            if (a_positions[i] >= insert_index)
                a_positions[i]++;
        }
    }
    
    vec = main_chain;
}
```

**特徴:**
- 独自の `binarySearchInsertionPoint` 関数を実装（比較回数のカウントが可能）
- 詳細なコメントで各ステップを説明
- `reserve()` を使用してメモリ再割り当てを最適化
- `a_positions` で挿入位置を追跡

---

### 2.2 コード構造と設計

#### 実装A (ex02/)

**構造:**
- フラットなディレクトリ構造（`PmergeMe.hpp`, `PmergeMe.cpp`, `main.cpp`）
- シンプルなクラス設計
- `EVAL_MODE` マクロで比較回数カウント機能を提供

**優れている点:**
1. **シンプルさ**: コードが簡潔で理解しやすい
2. **標準ライブラリの活用**: `std::lower_bound` を直接使用
3. **テンプレート化の可能性**: `ElementType` を使用して柔軟性を持たせている

**問題点:**
1. **重複チェック**: 入力の重複チェックが実装されていない
2. **エラーハンドリング**: エラー時に `return` するだけで、例外処理がない
3. **コードの重複**: vector と deque でほぼ同じコードが重複
4. **メモリ最適化**: `reserve()` を使用していない

#### 実装B (ex02_a/)

**構造:**
- 構造化されたディレクトリ（`srcs/`, `includes/`）
- 詳細なコメントとドキュメント
- 比較回数のカウント機能が標準装備

**優れている点:**
1. **メモリ管理**: `reserve()` を使用してメモリ再割り当てを最適化
2. **エラーハンドリング**: 例外処理を使用（`std::invalid_argument`）
3. **重複チェック**: 入力の重複を検出
4. **コードの分離**: vector と deque 用の関数が明確に分離
5. **比較回数のカウント**: デバッグ・検証に有用
6. **詳細なコメント**: アルゴリズムの各ステップを説明

**問題点:**
1. **出力形式**: 課題の要件と異なる出力形式（"Vector Before:", "Vector After:" など）
2. **コードの冗長性**: vector と deque でほぼ同じコードが重複（テンプレート化の余地あり）

---

### 2.3 入力処理と検証

#### 実装A

```21:39:ex02/PmergeMe.cpp
void PmergeMe::Start(int ac, char **av)
{
    for(int i = 1; i < ac; i++)
    {
        std::string str = av[i];
        for(size_t j = 0; j < str.length(); j++) {
            if(!isdigit(str[j])) {
                std::cerr << "Error : please enter a positive number." << std::endl;
                return;
            }
        }
        long n = std::atol(av[i]);
        if (n < 0 || n > INT_MAX) {
            std::cerr << "Error : Please enter integers between 0 and int_max." << std::endl;
            return;
        }
        _vector.push_back(static_cast<ElementType>(n));
        _deque.push_back(static_cast<ElementType>(n));
    }
```

**問題点:**
- 重複チェックが実装されていない
- エラー時に `return` するだけで、例外処理がない
- エラーメッセージが標準エラー出力に出るが、プログラムは正常終了する

#### 実装B

```54:85:ex02_a/srcs/PmergeMe.cpp
void PmergeMe::parseArguments(char **av)
{
    std::string args_string;
    for (int i = 1; av[i]; i++)
    {
        args_string += av[i];
        if (av[i + 1])
            args_string += " ";
    }

    if (!validateInput(args_string))
        throw std::invalid_argument("Error");

    std::istringstream string_stream(args_string);
    size_t value;
    while (string_stream >> value)
    {
        if (value < 0 || value > INT_MAX)
            throw std::invalid_argument("Error");
        _container_vector.push_back(static_cast<int>(value));
        _container_deque.push_back(static_cast<int>(value));
    }
    
    // 重複チェック
    std::vector<int> sorted_clone = _container_vector;
    std::sort(sorted_clone.begin(), sorted_clone.end());
    for (size_t i = 0; i < sorted_clone.size() - 1; ++i)
    {
        if (sorted_clone[i] == sorted_clone[i+1])
            throw std::invalid_argument("Error");
    }
}
```

**優れている点:**
- `std::istringstream` を使用（標準的で読みやすい）
- 重複チェックが実装されている
- 例外処理が適切
- `validateInput()` で入力検証を分離

---

### 2.4 時間計測

#### 実装A

```50:74:ex02/PmergeMe.cpp
    struct timeval start, end;
    gettimeofday(&start, NULL);
    #ifdef EVAL_MODE
    Number::cnt = 0;
    #endif
    SortVector(_vector);
    gettimeofday(&end, NULL);
    #ifdef EVAL_MODE
    std::cout << "Vector Comparisons: " << Number::cnt << std::endl;
    #endif
    long secs = end.tv_sec - start.tv_sec;
    long usecs = end.tv_usec - start.tv_usec;
    double VectTime = secs * 1000000.0 + usecs;
    gettimeofday(&start, NULL);
    #ifdef EVAL_MODE
    Number::cnt = 0;
    #endif
    SortDeque(_deque);
    gettimeofday(&end, NULL);
    #ifdef EVAL_MODE
    std::cout << "Deque Comparisons: " << Number::cnt << std::endl;
    #endif
    secs = end.tv_sec - start.tv_sec;
    usecs = end.tv_usec - start.tv_usec;
    double DequeTime = secs * 1000000.0 + usecs;
```

- `gettimeofday()` を使用（マイクロ秒精度）
- システム時間に依存（時刻変更の影響を受ける可能性がある）

#### 実装B

```479:493:ex02_a/srcs/PmergeMe.cpp
void PmergeMe::sort_Vector()
{
    _comparison_count_vector = 0;
    _start_time_vector = std::clock();
    fordJohnsonSort_Vector(_container_vector);
    _end_time_vector = std::clock();
}

void PmergeMe::sort_Deque()
{
    _comparison_count_deque = 0;
    _start_time_deque = std::clock();
    fordJohnsonSort_Deque(_container_deque);
    _end_time_deque = std::clock();
}
```

- `std::clock()` を使用（C++標準）
- CPU時間を計測（より正確）
- クラス内で時間計測を管理

**比較:**
- `gettimeofday()` はシステム時間に依存（時刻変更の影響を受ける）
- `std::clock()` はCPU時間を計測（より正確）

---

### 2.5 出力形式

#### 実装A

```41:85:ex02/PmergeMe.cpp
    std::cout << "Before: ";
    for(size_t i = 0; i < _vector.size(); i++) {
        std::cout << _vector[i] << " ";
        if(i > 4) {
            std::cout << "[...]";
            break;
        }
    }
    std::cout << std::endl;
    // ... ソート処理 ...
    std::cout << "After: ";
    for(size_t i = 0; i < _vector.size(); i++) {
        std::cout << _vector[i] << " ";
        if(i > 4) {
            std::cout << "[...]";
            break;
        }
    }
    std::cout << std::endl;
    std::cout << "Time to process a range of " << _vector.size() << " elements with std::vector : " << VectTime << " us" << std::endl;
    std::cout << "Time to process a range of " << _deque.size() << " elements with std::deque : " << DequeTime << " us" << std::endl;
```

- 出力形式は要件に準拠
- 最初の5要素のみ表示し、それ以降は `[...]` で省略

#### 実装B

```50:71:ex02_a/srcs/main.cpp
        std::cout << "Vector Before: ";
        Vsorter.printContainer_Vector();
        std::cout << std::endl;
        Vsorter.sort_Vector();
        std::cout << "Vector After: ";
        Vsorter.printContainer_Vector();
        std::cout << std::endl;
        Vsorter.printTime_Vector();
        Vsorter.printComparisonCount_Vector();
        std::cout << std::endl;
        std::cout << std::endl;
        std::cout << std::endl;
        PmergeMe Dsorter(argv);
        std::cout << "Deque Before: ";
        Dsorter.printContainer_Deque();
        std::cout << std::endl;
        Dsorter.sort_Deque();
        std::cout << "DequeAfter: ";
        Dsorter.printContainer_Deque();
        std::cout << std::endl;
        Dsorter.printTime_Deque();
        Dsorter.printComparisonCount_Deque();
```

- 出力形式が要件と異なる（"Vector Before:", "Vector After:" など）
- 比較回数も表示（デバッグに有用）
- 全要素を表示（省略なし）

**課題の要件:**
```
Before: 3 5 9 7 4
After: 3 4 5 7 9
Time to process a range of 5 elements with std::[.]: 0.00031 us
Time to process a range of 5 elements with std::[.]: 0.00014 us
```

実装Bは出力形式が要件と異なるため、修正が必要。

---

## 3. 詳細な技術的比較

### 3.1 メモリ管理

| 項目 | 実装A | 実装B |
|------|-------|-------|
| **メモリ管理方式** | STLコンテナ（自動管理） | STLコンテナ（自動管理） |
| **メモリ最適化** | ❌ `reserve()` 未使用 | ✅ `reserve()` 使用 |
| **RAII準拠** | ✅ | ✅ |
| **例外安全性** | ✅ 高い | ✅ 高い |

### 3.2 エラーハンドリング

| 項目 | 実装A | 実装B |
|------|-------|-------|
| **エラー検出** | `return` で処理 | 例外処理（`std::invalid_argument`） |
| **重複チェック** | ❌ 未実装 | ✅ 実装済み |
| **エラーメッセージ** | "Error : please enter a positive number." | "Error" |
| **推奨度** | ⚠️ 改善が必要 | ✅ 推奨 |

### 3.3 コードの保守性

| 項目 | 実装A | 実装B |
|------|-------|-------|
| **可読性** | ✅ 高い（シンプル） | ✅ 高い（詳細なコメント） |
| **モジュール性** | ⚠️ 中程度 | ✅ 高い |
| **コメント** | ❌ 少ない | ✅ 適切（日本語コメントあり） |
| **重複コード** | ❌ 多い（vector/deque） | ❌ 多い（vector/deque） |
| **ディレクトリ構造** | ⚠️ フラット | ✅ 構造化（srcs/includes） |

### 3.4 コンパイルとビルド

#### 実装A

```1:27:ex02/Makefile
NAME = PmergeMe

CXX = c++

FLAGS = -Wall -Werror -Wextra -std=c++98

SRC = main.cpp PmergeMe.cpp

OBJ = $(SRC:.cpp=.o)

all : $(NAME)

%.o : %.cpp
	$(CXX) $(FLAGS) -c $< -o $@

$(NAME) : $(OBJ)
	$(CXX) $(FLAGS) $(OBJ) -o $(NAME)

clean :
	rm -f $(OBJ)

fclean : clean
	rm -f $(NAME)

re : fclean all

.PHONY : all clean fclean re
```

- シンプルなMakefile
- **問題**: 208行目のコンパイルエラーにより、現在はビルドできない

#### 実装B

```1:41:ex02_a/Makefile
CXX = c++
CXXFLAGS = -Wall -Wextra -Werror -std=c++98 

SRCS_DIR = srcs
OBJS_DIR = objects

SRCS_FILES =	main.cpp \
				PmergeMe.cpp \

SRCS = $(addprefix $(SRCS_DIR)/, $(SRCS_FILES))

OBJS = $(addprefix $(OBJS_DIR)/, $(SRCS_FILES:.cpp=.o))

NAME =   PmergeMe

all: $(NAME)

$(OBJS_DIR):
	mkdir -p $(OBJS_DIR)

$(NAME): $(OBJS_DIR) $(OBJS)
	$(CXX) $(CXXFLAGS) $(OBJS) -o $(NAME)

$(OBJS_DIR)/%.o: $(SRCS_DIR)/%.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -rf $(OBJS_DIR)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
```

- 構造化されたMakefile（`srcs/`, `objects/` ディレクトリを使用）
- オブジェクトファイルを別ディレクトリに配置

---

## 4. 要件適合性の評価

### 実装A (ex02/)

| 要件 | 適合性 | 備考 |
|------|--------|------|
| Ford-Johnson アルゴリズム | ✅ **合格** | 正しく実装されている |
| vector/deque でのソート | ✅ | 両方実装されている |
| 処理時間の表示 | ✅ | 実装されている |
| 入力検証 | ⚠️ 部分的 | 重複チェックが未実装 |
| 出力形式 | ✅ | 要件に準拠 |
| **コンパイル** | ✅ | 正常にコンパイル可能 |
| **総合評価** | ⚠️ **改善推奨** | 重複チェックの実装が推奨 |

### 実装B (ex02_a/)

| 要件 | 適合性 | 備考 |
|------|--------|------|
| Ford-Johnson アルゴリズム | ✅ **合格** | 正しく実装されている |
| vector/deque でのソート | ✅ | 両方実装されている |
| 処理時間の表示 | ✅ | 実装されている |
| 入力検証 | ✅ | 重複チェックも含む |
| 出力形式 | ❌ **不合格** | 要件と異なる形式 |
| **コンパイル** | ✅ | 正常にコンパイル可能 |
| **総合評価** | ⚠️ **修正が必要** | 出力形式の修正が必要 |

---

## 5. 推奨事項

### 実装A に対する改善提案

1. **重複チェックの実装**
   - 入力の重複を検出する機能を追加

3. **エラーハンドリングの改善**
   - `return` ではなく、例外処理を使用することを検討

4. **メモリ最適化**
   - `reserve()` を使用してメモリ再割り当てを最適化

5. **コードの重複削減**
   - vector と deque の処理をテンプレート化することを検討

### 実装B に対する改善提案

1. **最重要**: 出力形式の修正
   - 課題の要件に合わせて出力形式を調整
   - "Before:", "After:" の形式に変更
   - `std::vector` / `std::deque` の表記を `std::[vector]` / `std::[deque]` に変更

2. **出力の省略**
   - 最初の5要素のみ表示し、それ以降は `[...]` で省略

3. **コードの重複削減**
   - vector と deque の処理をテンプレート化することを検討

4. **エラーメッセージの改善**
   - "Error" ではなく、より具体的なメッセージを検討（ただし、課題の要件では "Error" で良い可能性もある）

---

## 6. 結論

### 総合評価

| 実装 | アルゴリズム | コード品質 | 要件適合性 | コンパイル | 総合評価 |
|------|-------------|-----------|-----------|-----------|---------|
| **実装A** | ✅ | ⚠️ | ⚠️ | ✅ | ⚠️ **改善推奨** |
| **実装B** | ✅ | ✅ | ⚠️ | ✅ | ⚠️ **修正が必要** |

### 最終推奨

- **実装A (ex02/)**: Ford-Johnson アルゴリズムは正しく実装されており、コンパイルも正常に通る。ただし、重複チェックの実装とエラーハンドリングの改善が推奨される。

- **実装B (ex02_a/)**: Ford-Johnson アルゴリズムは正しく実装されており、コード品質も高いが、**出力形式が要件と異なる**ため、修正が必要。

**推奨される修正順序:**

1. **実装A**: 重複チェックの実装 → エラーハンドリングの改善 → メモリ最適化（`reserve()` の使用）
2. **実装B**: 出力形式の修正 → 出力の省略機能の追加

両方の実装とも、Ford-Johnson アルゴリズムの実装自体は正しく、要件を満たしています。ただし、細かい部分で改善の余地があります。

---

## 7. 参考資料

- **The Art of Computer Programming, Volume 3: Sorting and Searching**
  - Section 5.3.1 "Minimum-Comparison Sorting" (180ページ以降)
- **Ford-Johnson Algorithm**: 
  - [Human Explanation & Visualisation](https://dev.to/emuminov/human-explanation-and-step-by-step-visualisation-of-the-ford-johnson-algorithm-5g91)
  - [MMIX Supplement, Section 5.3.1](https://mmix.cs.hm.edu/supplement/5.3.1/index.html)
- **CPP09.pdf**: 42課題の要件定義

---

**作成日**: 2024年
**レビュー対象**: CPP09 Exercise 02: PmergeMe (ex02/ vs ex02_a/)

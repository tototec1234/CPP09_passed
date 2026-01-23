# Exercise 02: PmergeMe 実装比較分析レビュー

## 概要

本ドキュメントは、42課題 CPP09 Exercise 02: PmergeMe の2つの実装を比較分析したレビューです。

- **実装A**: `cppModule09/ex02` - 通常のマージソート + 挿入ソート
- **実装B**: `CPP09/c++9/ex02` - Ford-Johnson (merge-insertion sort) アルゴリズム

---

## 1. 要件確認

### 課題の要件（TAOCP Vol 3, Section 5.3.1 に基づく）

1. **Ford-Johnson アルゴリズム（merge-insertion sort）** を実装すること
2. `std::vector` と `std::deque` の2つのコンテナでソートを実行
3. それぞれの処理時間を表示
4. 入力の検証（正の整数、重複なし）

### Ford-Johnson アルゴリズムの特徴

- **ペアリング**: 要素をペアにし、各ペア内で比較
- **Main chain / Pend の分離**: 大きい方を main chain、小さい方を pend とする
- **再帰的ソート**: main chain を再帰的に Ford-Johnson でソート
- **Jacobsthal 順での挿入**: pend を Jacobsthal 数列に基づく順序で二分探索挿入

---

## 2. 実装比較

### 2.1 アルゴリズムの実装

| 項目 | 実装A (cppModule09/ex02) | 実装B (CPP09/c++9/ex02) |
|------|-------------------------|------------------------|
| **アルゴリズム** | ❌ 通常のマージソート + 挿入ソート | ✅ Ford-Johnson (merge-insertion) |
| **ペアリング** | ❌ なし | ✅ 実装済み |
| **Main chain / Pend** | ❌ なし | ✅ 実装済み |
| **Jacobsthal 数列** | ❌ なし | ✅ 実装済み |
| **二分探索挿入** | ❌ なし（通常のマージ） | ✅ 実装済み |
| **要件適合性** | ❌ **要件を満たしていない** | ✅ **要件を満たしている** |

#### 実装Aの問題点

```cpp
// cppModule09/ex02/PmergeMe.cpp (170-181行目)
void PmergeMe::mergeSortVector(std::vector<int>&massive, int b, int e)
{
    if (e - b <= threshold)
        insertionSortVector(massive, b, e);
    else
    {
        int m = b + (e - b) / 2;
        mergeSortVector(massive, b, m);
        mergeSortVector(massive, m+1, e);
        mergeSortVector(massive, b, m, e);  // 通常のマージ処理
    }
}
```

これは**通常のマージソート**であり、Ford-Johnson アルゴリズムではありません。

#### 実装Bの正しい実装

```cpp
// CPP09/c++9/ex02/srcs/PmergeMe.cpp (191-332行目)
void PmergeMe::fordJohnsonSort_Vector(std::vector<int>& vec)
{
    // ステップ1: ペアリングとペア内ソート
    // ステップ2: 大きい方の要素を再帰的にソート
    // ステップ3: メインチェーンと保留要素のリストを作成
    // ステップ4: 最適な順番での挿入（Jacobsthal順）
}
```

Ford-Johnson アルゴリズムの各ステップが正しく実装されています。

---

### 2.2 コード構造と設計

#### 実装A (cppModule09/ex02)

**構造:**
- 生ポインタ (`int* massiveDynamics`) を使用
- 静的メンバ変数で状態管理
- 入力処理が複雑（文字列操作中心）

**問題点:**
1. **メモリ管理**: 生ポインタと `new[]` / `delete[]` を使用（RAII原則に反する）
2. **コピーコンストラクタ/代入演算子**: 実装が不完全（`(void)op;` のみ）
3. **エラーハンドリング**: 静的変数 `errn` でエラー状態を管理（非推奨）
4. **コードの重複**: vector と deque でほぼ同じコードが重複

```cpp
// 不完全なコピーコンストラクタ
PmergeMe::PmergeMe(const PmergeMe& op)
{
    (void)op;  // 何もしていない！
}
```

#### 実装B (CPP09/c++9/ex02)

**構造:**
- STLコンテナを直接使用（`std::vector<int>`, `std::deque<int>`）
- RAII原則に準拠
- 比較回数のカウント機能あり

**優れている点:**
1. **メモリ管理**: STLコンテナを使用（自動メモリ管理）
2. **コピーコンストラクタ/代入演算子**: 正しく実装されている
3. **コードの分離**: vector と deque 用の関数が明確に分離
4. **追加機能**: 比較回数のカウント（デバッグ・検証に有用）

```cpp
// 正しく実装されたコピーコンストラクタ
PmergeMe& PmergeMe::operator=(const PmergeMe& rhs)
{
    if (this != &rhs)
    {
        _container_vector = rhs._container_vector;
        _container_deque = rhs._container_deque;
        // ... 他のメンバも適切にコピー
    }
    return (*this);
}
```

---

### 2.3 入力処理と検証

#### 実装A

```cpp
// cppModule09/ex02/PmergeMe.cpp (60-92行目)
void PmergeMe::extract( void )
{
    // 文字列を手動でパース
    // '+' の処理が複雑
    // エラー処理が静的変数に依存
}
```

**問題点:**
- 文字列操作が複雑で読みにくい
- `+` 記号の処理ロジックが分かりにくい
- エラー状態を静的変数で管理（スレッドセーフでない）

#### 実装B

```cpp
// CPP09/c++9/ex02/srcs/PmergeMe.cpp (54-85行目)
void PmergeMe::parseArguments(char **av)
{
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

---

### 2.4 時間計測

#### 実装A

```cpp
// cppModule09/ex02/main.cpp
struct timeval t_start1, t_start2, t_end1, t_end2;
gettimeofday(&t_start1, 0);
// ...
gettimeofday(&t_end1, 0);
```

- `gettimeofday()` を使用（マイクロ秒精度）
- 時間計測が main 関数内にある

#### 実装B

```cpp
// CPP09/c++9/ex02/srcs/PmergeMe.cpp
_start_time_vector = std::clock();
fordJohnsonSort_Vector(_container_vector);
_end_time_vector = std::clock();
```

- `std::clock()` を使用（C++標準）
- クラス内で時間計測を管理

**比較:**
- `gettimeofday()` はシステム時間に依存（時刻変更の影響を受ける）
- `std::clock()` はCPU時間を計測（より正確）

---

### 2.5 出力形式

#### 実装A

```cpp
std::cout << "Before: ";
p.getUnsorted();
std::cout << "After: ";
p.getSorted(vec);
std::cout << "Time to process a range of "
    << vec.size() << " elements with std::[vector] " 
    << p.getTime(t_start1, t_end1) << " us" << std::endl;
```

- 出力形式は要件に準拠
- ただし、`std::[vector]` と `std::[deque]` の表記が不完全

#### 実装B

```cpp
std::cout << "Vector Before: ";
Vsorter.printContainer_Vector();
std::cout << "Vector After: ";
Vsorter.printContainer_Vector();
Vsorter.printTime_Vector();
Vsorter.printComparisonCount_Vector();
```

- 比較回数も表示（デバッグに有用）
- 出力が明確に分離されている

---

## 3. 詳細な技術的比較

### 3.1 メモリ管理

| 項目 | 実装A | 実装B |
|------|-------|-------|
| **メモリ管理方式** | 生ポインタ + `new[]`/`delete[]` | STLコンテナ（自動管理） |
| **RAII準拠** | ❌ | ✅ |
| **例外安全性** | ⚠️ 低い（メモリリークの可能性） | ✅ 高い |
| **推奨度** | ❌ 非推奨 | ✅ 推奨 |

### 3.2 エラーハンドリング

| 項目 | 実装A | 実装B |
|------|-------|-------|
| **エラー検出** | 静的変数 `errn` | 例外処理 |
| **スレッドセーフ** | ❌ | ✅ |
| **エラーメッセージ** | "Error: Incorrect Inputs" | "Error" |
| **推奨度** | ❌ 非推奨 | ✅ 推奨 |

### 3.3 コードの保守性

| 項目 | 実装A | 実装B |
|------|-------|-------|
| **可読性** | ⚠️ 中程度 | ✅ 高い |
| **モジュール性** | ⚠️ 中程度 | ✅ 高い |
| **コメント** | ❌ 少ない | ✅ 適切（日本語コメントあり） |
| **重複コード** | ❌ 多い | ✅ 少ない |

---

## 4. 要件適合性の評価

### 実装A (cppModule09/ex02)

| 要件 | 適合性 | 備考 |
|------|--------|------|
| Ford-Johnson アルゴリズム | ❌ **不合格** | 通常のマージソートを実装 |
| vector/deque でのソート | ✅ | 両方実装されている |
| 処理時間の表示 | ✅ | 実装されている |
| 入力検証 | ⚠️ 部分的 | `+` 記号の処理が不完全 |
| **総合評価** | ❌ **要件を満たしていない** | |

### 実装B (CPP09/c++9/ex02)

| 要件 | 適合性 | 備考 |
|------|--------|------|
| Ford-Johnson アルゴリズム | ✅ **合格** | 正しく実装されている |
| vector/deque でのソート | ✅ | 両方実装されている |
| 処理時間の表示 | ✅ | 実装されている |
| 入力検証 | ✅ | 重複チェックも含む |
| **総合評価** | ✅ **要件を満たしている** | |

---

## 5. 推奨事項

### 実装A に対する改善提案

1. **最重要**: Ford-Johnson アルゴリズムを実装する
   - ペアリング、main chain/pend の分離、Jacobsthal 順での挿入を実装

2. **メモリ管理の改善**
   - 生ポインタをやめ、STLコンテナを使用

3. **コピーコンストラクタ/代入演算子の修正**
   - 現在は空実装のため、正しく実装する

4. **エラーハンドリングの改善**
   - 静的変数ではなく、例外処理を使用

5. **コードの重複削減**
   - vector と deque の処理をテンプレート化することを検討

### 実装B に対する改善提案

1. **出力形式の統一**
   - 課題の要件に合わせて出力形式を調整（`std::vector` / `std::deque` の表記）

2. **エラーメッセージの改善**
   - "Error" ではなく、より具体的なメッセージを検討

3. **コメントの追加**
   - アルゴリズムの各ステップについて、より詳細なコメントを追加

---

## 6. 結論

### 総合評価

| 実装 | アルゴリズム | コード品質 | 要件適合性 | 総合評価 |
|------|-------------|-----------|-----------|---------|
| **実装A** | ❌ | ⚠️ | ❌ | ❌ **不合格** |
| **実装B** | ✅ | ✅ | ✅ | ✅ **合格** |

### 最終推奨

- **実装B (CPP09/c++9/ex02)** が課題の要件を正しく満たしており、コード品質も高い
- **実装A (cppModule09/ex02)** は、Ford-Johnson アルゴリズムを実装していないため、要件を満たしていない

実装Aを使用する場合は、上記の改善提案に従って修正が必要です。特に、Ford-Johnson アルゴリズムの実装が必須です。

---

## 7. 参考資料

- **The Art of Computer Programming, Volume 3: Sorting and Searching**
  - Section 5.3.1 "Minimum-Comparison Sorting" (180ページ以降)
- **Ford-Johnson Algorithm**: 
  - [Human Explanation & Visualisation](https://dev.to/emuminov/human-explanation-and-step-by-step-visualisation-of-the-ford-johnson-algorithm-5g91)
  - [MMIX Supplement, Section 5.3.1](https://mmix.cs.hm.edu/supplement/5.3.1/index.html)

---

**作成日**: 2024年
**レビュー対象**: CPP09 Exercise 02: PmergeMe

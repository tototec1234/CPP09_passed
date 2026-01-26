# CPP09 ex00 Bitcoin Exchange — 内部で double を使用することの根拠レポート

## 1. 課題の記載と実装方針

### 1.1 課題の文言

> A valid value must be either a **float** or a positive integer, between 0 and 1000.

### 1.2 主張

- 課題が言っているのは**入力の種類**（小数 or 正の整数）であり、**実装で使う C++ の型**の指定ではない。
- 入力は `"3"` や `"1.2"` として受け、`value * exchange_rate` を表示している限り、仕様は満たしている。
- 内部計算に **`double`** を用いることは、**「float or positive integer を受け付けて扱う」という仕様に反しない**。

---

## 2. ディフェンスのポイント（42 レビュー用）

### 2.1 「float / integer」は入出力の扱い

- **入力**: 小数または正の整数の形で与えられる。
- **出力**: それに応じた値として表示する。
- いずれも**データの種類**の規定であり、「`float` 型を使え」という制約ではない。

### 2.2 C++ における double の位置づけ

- リテラル `3.14` は `double`。
- `std::strtod` は `double` を返す。
- 多くの数学関数も `double` がデフォルト。
- 「浮動小数点計算は、特に指定がなければ `double` を使う」は一般的な C++ の慣習。

### 2.3 精度とスーパーセット的な関係

- **double は float より広い範囲・高い精度**を持つ。
- **float で表現できる値は double でも正確に表現できる**（表現範囲・精度の包含）。
- したがって、内部で `double` を使うことは「float を受け付けて扱う」仕様に反しない。

### 2.4 レビューで使える一文（英語）

> "The subject describes the *kind* of input (float or positive integer), not the C++ type. We accept that input and compute with `double` for better precision. The program still only accepts floats or positive integers as input and shows correct results."

---

## 3. エビデンスとなる URL

### 3.1 cplusplus.com

| 用途 | URL | 備考 |
|------|-----|------|
| 浮動小数点の型・定数 | https://cplusplus.com/reference/cfloat/ | `FLT_*` / `DBL_*` で float / double の範囲・精度の違いを確認できる |
| float vs double（フォーラム） | https://cplusplus.com/forum/beginner/214007/ | double が高精度・デフォルト推奨の説明 |
| double * float 時の扱い | https://cplusplus.com/forum/general/182177/ | 混在時は double に昇格、double の方が高精度との議論 |

### 3.2 cppreference.com

| 用途 | URL | 備考 |
|------|-----|------|
| 基本型（浮動小数点型） | https://en.cppreference.com/w/cpp/language/types | float / double / long double の説明、double が倍精度であること |
| 浮動小数点リテラル | https://en.cppreference.com/w/cpp/language/floating_literal | `3.14` が `double` であることの規定。「標準的な浮動小数点は double」の根拠 |

### 3.3 日本語サイト

| 用途 | URL | 備考 |
|------|-----|------|
| 倍精度浮動小数点数型 | https://e-words.jp/w/倍精度浮動小数点数型.html | double が float より広い範囲・高精度、「float で表現可能な値は double でも表現できる」などの説明 |
| double 型 | https://e-words.jp/w/double型.html | double の概要・精度・範囲 |
| IEEE 754 | https://ja.wikipedia.org/wiki/IEEE_754 | 単精度（float）と倍精度（double）のビット構成・精度の違い |

### 3.4 42 公式について

- 課題文では **「使用する C++ の型（float / double）」は指定されていない**。
- 42 公式ドキュメントに「Bitcoin Exchange で double を使う/使わない」等の記述は見当たらない。
- したがって **「課題は入力の形式の話であり、内部で double を使うことは仕様違反ではない」** と説明するのが妥当。

---

## 4. まとめ表（主張 ↔ 参照先）

| 主張 | 参照先 |
|------|--------|
| double の方が float より高精度・広い範囲 | cplusplus.com \<cfloat\>、フォーラム「float vs double」 |
| リテラル 3.14 は double／標準的な浮動小数点型は double | cppreference "Floating-point literal" / "Floating-point types" |
| float で表現できる値は double でも表現できる（日本語） | e-words「倍精度浮動小数点数型」「double型」 |
| 単精度と倍精度の仕様の違い（IEEE 754） | 日本語 Wikipedia「IEEE 754」 |

---

## 5. 実証的エビデンス（検証コードと検証結果）

### 5.1 概要

実際のデータセット（`data.csv`）を使用して、`strtod()`（double）と`strtof()`（float）の精度の違いを検証しました。検証には10^15スケーリング手法を使用し、誤差を整数値として定量化しています。

### 5.2 検証結果のサマリー

- **誤差が確認されたレコード数**: 1,286件（全1,613件中）
- **最大誤差**: 0.0025（2.5ミリ） - 2021-10-21のレコード（66063.56）
- **最大相対誤差**: 約5.5e-08（約0.0000055%）

### 5.3 差が大きい上位3レコード

| 順位 | 日付 | 元の値 | double値 | float値 | 差 | 相対誤差 |
|------|------|--------|----------|---------|-----|----------|
| 1 | 2021-10-21 | 66063.56 | 66063.559999999997672 | 66063.562500000000000 | 2.5000000023e-03 | 3.7842344589e-08 |
| 2 | 2022-03-25 | 44334.33 | 44334.330000000001746 | 44334.328125000000000 | 1.8750000017e-03 | 4.2211827771e-08 |
| 3 | 2022-03-22 | 42372.67 | 42372.669999999998254 | 42372.671875000000000 | 1.8750000017e-03 | 4.4250220761e-08 |

### 5.4 10^15スケーリング手法による誤差の定量化

スケーリング（Scaling）手法により、小数点以下を10^15倍して整数として比較することで、誤差を明確に可視化しました。

**10^15を採用した根拠**:
- doubleの精度は約15-17桁の10進数有効数字を持つが、実用的には15桁が安全
- 10^15倍：doubleの精度範囲内で誤差を正確に整数値化可能
- 10^17倍：doubleの精度限界に近く、丸め誤差の影響が大きくなる
- long long型の範囲（約±9×10^18）内で安全に扱える

**検証結果の例（66063.56）**:
- Original decimal part * 10^15: 560000000000000
- double decimal part * 10^15: 559999999997671 (error: -2329)
- float decimal part * 10^15: 562500000000000 (error: 2500000000000)
- double error scaled: -0.000000000002329
- float error scaled: 0.002500000000000

### 5.5 実際の換算での影響

1000 BTCをレート66063.56で換算した場合（Test Case 1: 2021-10-21）：

| Type | Result (USD) |
|------|-------------:|
| strtod() -> double | 66,063,560.00 |
| strtof() -> float | 66,063,562.50 |

- **誤差**: 2.50 USD

> **注釈**: 66,063,560.00 USDを1ドル=160円のレートで換算すると、10,570,169,600円（百五億円）となります。

1000 BTCをレート44334.33で換算した場合（Test Case 2: 2022-03-25）：

| Type | Result (USD) |
|------|-------------:|
| strtod() -> double | 44,334,330.00 |
| strtof() -> float | 44,334,328.13 |

- **誤差**: 1.87 USD

> **注釈**: 1.87 USDあればピザ買えるかも！

この誤差は、金融計算において無視できないレベルです。

### 5.6 0-1000範囲での誤差分析

課題で指定されている範囲（0-1000）での検証結果：

- **最大相対誤差**: 0.000002235180000% (約2.2e-6%)
- **最悪ケース**: 0.01（最小値に近い値）
- **誤差の絶対値**: 0.000000223517418

0-1000範囲では誤差は小さいですが、以下の理由からdoubleの使用を推奨します：
1. 将来の拡張性（範囲が拡張される可能性）
2. 一貫性（exchange rateの格納にdoubleを使用）
3. 金融計算のベストプラクティス

### 5.7 検証コード

以下のC++98準拠の検証コードを作成・実行しました：

1. **`verify_precision.cpp`**: 上位3ケースの詳細検証
   - 文字列から直接`strtod()`と`strtof()`で変換
   - 10^15スケーリングによる誤差の定量化
   - 元の文字列との誤差を明確に表示

2. **`search_precision_errors.cpp`**: 全データセットの誤差検索
   - 1,613件のレコードを分析
   - 誤差が大きい順にソート
   - 各レコードの詳細な誤差情報を表示

3. **`test_btc_conversion.cpp`**: 実際の換算での誤差影響
   - 1000 BTC × exchange_rateの計算
   - floatとdoubleの結果の比較
   - 誤差の許容範囲に関する分析

### 5.8 検証コードの場所

- `CPP09/ex00/verify_precision.cpp`
- `CPP09/ex00/search_precision_errors.cpp`
- `CPP09/ex00/test_btc_conversion.cpp`

詳細な検証レポートは以下を参照：
- `CPP09/docs_cpp09/ex00_precision_verification.md`
- `CPP09/ex00/analyze_range_impact.md`

---

## 6. 本レポートの参照元

- 上記 URL は 2026 年 1 月時点のものです。リンク切れや内容の変更があり得るため、必要に応じて再確認してください。
- ex00 の `BitcoinExchange.hpp` 内の `_CoinsData` コメントとも整合する内容です。
- 検証コードは C++98 準拠で、実際のデータセット（`data.csv`）を使用して検証済みです。

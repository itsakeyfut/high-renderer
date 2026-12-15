#pragma once

// ビルド構成。UE の Debug / Development / Shipping に当たる。
//
// - Debug（cuno の dev）: 最適化なし。HR_CHECK あり
// - Development（cuno の release）: 最適化あり。HR_CHECK あり
// - Shipping: 最適化あり。HR_CHECK なし。HR_BUILD_SHIPPING=1 を定義して選ぶ
//   （cuno 0.6.0 では、ワークスペース全体で使う独自プロファイルを書けないため、まだ使わない）
//
// 構成による切り替えは NDEBUG などを直接見ずに、このヘッダのマクロで行う。
// 判定を 1 か所に集め、構成を足したり変えたりしても、ここだけを直せば済むようにする。

#ifndef HR_BUILD_SHIPPING
#define HR_BUILD_SHIPPING 0
#endif

#ifdef NDEBUG
#define HR_BUILD_DEBUG 0
#else
#define HR_BUILD_DEBUG 1
#endif

// HR_CHECK / HR_VERIFY で確かめるか。UE の DO_CHECK に当たる
#if HR_BUILD_SHIPPING
#define HR_DO_CHECK 0 
#else
#define HR_DO_CHECK 1
#endif

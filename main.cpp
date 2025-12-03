#include "Matrix4x4.h"
#include "Vector3.h"

#include <Novice.h>
#include <cmath>

const char kWindowTitle[] = "LE2B_28_ヤマダ_ナオ_MT4_01_01_確認課題";

using namespace KamataEngine;

// 行列の表示
static const int kRowHeight = 20;
static const int kColumnWidth = 60;

void MatrixScreenPrintf(int x, int y, const Matrix4x4 &matrix,
                        const char *label) {
  Novice::ScreenPrintf(x, y + 20, "%s", label);

  for (int row = 0; row < 4; ++row) {
    for (int column = 0; column < 4; ++column) {
      Novice::ScreenPrintf(x + column * kColumnWidth, 40 + y + row * kRowHeight,
                           "%6.03f", matrix.m[row][column]);
    }
  }
}

// 正規化
Vector3 Normalize(const Vector3 &v) {
  float length = std::sqrtf(v.x * v.x + v.y * v.y + v.z * v.z);

  return {v.x / length, v.y / length, v.z / length};
}

// 任意軸回転の回転行列
Matrix4x4 MakeRotateAxisAngle(const Vector3 &axis, float angle) {

  // 正規化
  Vector3 normalize = Normalize(axis);

  float cos = std::cosf(angle);
  float sin = std::sinf(angle);

  Matrix4x4 result{};

  // 行ベクトル前提のロドリゲスの回転行列
  //  1行目
  result.m[0][0] = normalize.x * normalize.x * (1.0f - cos) + cos;
  result.m[0][1] = normalize.x * normalize.y * (1.0f - cos) + normalize.z * sin;
  result.m[0][2] = normalize.x * normalize.z * (1.0f - cos) - normalize.y * sin;
  result.m[0][3] = 0.0f;

  // 2行目
  result.m[1][0] = normalize.y * normalize.x * (1.0f - cos) - normalize.z * sin;
  result.m[1][1] = normalize.y * normalize.y * (1.0f - cos) + cos;
  result.m[1][2] = normalize.y * normalize.z * (1.0f - cos) + normalize.x * sin;
  result.m[1][3] = 0.0f;

  // 3行目
  result.m[2][0] = normalize.z * normalize.x * (1.0f - cos) + normalize.y * sin;
  result.m[2][1] = normalize.z * normalize.y * (1.0f - cos) - normalize.x * sin;
  result.m[2][2] = normalize.z * normalize.z * (1.0f - cos) + cos;
  result.m[2][3] = 0.0f;

  // 同次座標の最後の行
  result.m[3][0] = 0.0f;
  result.m[3][1] = 0.0f;
  result.m[3][2] = 0.0f;
  result.m[3][3] = 1.0f;

  return result;
}

// Windowsアプリでのエントリーポイント(main関数)
int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int) {

  // ライブラリの初期化
  Novice::Initialize(kWindowTitle, 1280, 720);

  // キー入力結果を受け取る箱
  char keys[256] = {0};
  char preKeys[256] = {0};

  Vector3 axis = {1.0f, 1.0f, 1.0f};
  float angle = 0.44f;
  Matrix4x4 rotateMatrix = MakeRotateAxisAngle(axis, angle);

  // ウィンドウの×ボタンが押されるまでループ
  while (Novice::ProcessMessage() == 0) {
    // フレームの開始
    Novice::BeginFrame();

    // キー入力を受け取る
    memcpy(preKeys, keys, 256);
    Novice::GetHitKeyStateAll(keys);

    ///
    /// ↓更新処理ここから
    ///

    ///
    /// ↑更新処理ここまで
    ///

    ///
    /// ↓描画処理ここから
    ///

    MatrixScreenPrintf(0, 0, rotateMatrix, "rotateMatrix");

    ///
    /// ↑描画処理ここまで
    ///

    // フレームの終了
    Novice::EndFrame();

    // ESCキーが押されたらループを抜ける
    if (preKeys[DIK_ESCAPE] == 0 && keys[DIK_ESCAPE] != 0) {
      break;
    }
  }

  // ライブラリの終了
  Novice::Finalize();
  return 0;
}

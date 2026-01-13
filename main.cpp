#include <Novice.h>

#include "../../../KamataEngine/DirectXGame/math/Matrix4x4.h"
#include "../../../KamataEngine/DirectXGame/math/Vector3.h"

#include <cmath>

const char kWindowTitle[] = "LE2B_28_ヤマダ_ナオ_MT4_01_02_確認課題";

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

// 大きさ
float Length(const Vector3 &v) {
  return std::sqrtf(v.x * v.x + v.y * v.y + v.z * v.z);
}

// 正規化
Vector3 Normalize(const Vector3 &v) {
  float length = Length(v);

  if (length == 0.0f) {
    return {0.0f, 0.0f, 0.0f};
  }

  return {v.x / length, v.y / length, v.z / length};
}

// 外積
Vector3 Cross(const Vector3 &v1, const Vector3 &v2) {
  return {v1.y * v2.z - v1.z * v2.y, v1.z * v2.x - v1.x * v2.z,
          v1.x * v2.y - v1.y * v2.x};
}

// 内積
float Dot(const Vector3 &v1, const Vector3 &v2) {
  return v1.x * v2.x + v1.y * v2.y + v1.z * v2.z;
}

Matrix4x4 DirectionToDirection(Vector3 from, Vector3 to) {
  from = Normalize(from);
  to = Normalize(to);

  Vector3 cross = Cross(from, to);
  float c = Dot(from, to);

  // 浮動小数誤差対策（念のため）
  c = std::fmaxf(-1.0f, std::fminf(1.0f, c));

  // 同方向（ほぼ）
  if (c > 0.9999f) {
    return Matrix4x4{1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1};
  }

  // 真逆（ほぼ）
  if (c < -0.9999f) {

    // ★資料の選び方：n = [uy, -ux, 0] など
    Vector3 n;
    if (std::fabsf(from.x) > 1e-6f || std::fabsf(from.y) > 1e-6f) {
      n = Normalize(Vector3{from.y, -from.x, 0.0f}); // z=0 の軸
    } else {
      n = Normalize(Vector3{from.z, 0.0f, -from.x}); // 保険
    }

    // 180度回転：R = -I + 2 n n^T
    return Matrix4x4{2 * n.x * n.x - 1,
                     2 * n.x * n.y,
                     2 * n.x * n.z,
                     0,
                     2 * n.y * n.x,
                     2 * n.y * n.y - 1,
                     2 * n.y * n.z,
                     0,
                     2 * n.z * n.x,
                     2 * n.z * n.y,
                     2 * n.z * n.z - 1,
                     0,
                     0,
                     0,
                     0,
                     1};
  }


  float s = Length(cross);
  Vector3 n = Normalize(cross);

  // ここは「あなたの環境の行列の流儀」に合わせてOK（±sinや転置が変わる）
  return Matrix4x4{n.x * n.x * (1.0f - c) + c,
                   n.x * n.y * (1.0f - c) + n.z * s,
                   n.x * n.z * (1.0f - c) - n.y * s,
                   0,
                   n.x * n.y * (1.0f - c) - n.z * s,
                   n.y * n.y * (1.0f - c) + c,
                   n.y * n.z * (1.0f - c) + n.x * s,
                   0,
                   n.x * n.z * (1.0f - c) + n.y * s,
                   n.y * n.z * (1.0f - c) - n.x * s,
                   n.z * n.z * (1.0f - c) + c,
                   0,
                   0,
                   0,
                   0,
                   1};
}


// Windowsアプリでのエントリーポイント(main関数)
int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int) {

  // ライブラリの初期化
  Novice::Initialize(kWindowTitle, 1280, 720);

  // キー入力結果を受け取る箱
  char keys[256] = {0};
  char preKeys[256] = {0};

  Vector3 from0 = Normalize(Vector3{1.0f, 0.7f, 0.5f});
  Vector3 to0 = {-from0.x, -from0.y, -from0.z};

  Vector3 from1 = Normalize(Vector3{-0.6f, 0.9f, 0.2f});
  Vector3 to1 = Normalize(Vector3{0.4f, 0.7f, -0.5f});

  Matrix4x4 rotateMatrix0 =
      DirectionToDirection(Normalize(Vector3{1.0f, 0.0f, 0.0f}),
                           Normalize(Vector3{-1.0f, 0.0f, 0.0f}));
  Matrix4x4 rotateMatrix1 = DirectionToDirection(from0, to0);
  Matrix4x4 rotateMatrix2 = DirectionToDirection(from1, to1);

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

    MatrixScreenPrintf(0, 0, rotateMatrix0, "rotateMatrix0");
    MatrixScreenPrintf(0, kRowHeight * 5, rotateMatrix1, "rotateMatrix1");
    MatrixScreenPrintf(0, kRowHeight * 10, rotateMatrix2, "rotateMatrix2");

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

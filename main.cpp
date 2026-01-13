#include <Novice.h>

#include <cmath>

const char kWindowTitle[] = "LE2B_28_ヤマダ_ナオ_MT4_01_03_確認課題";

struct Quaternion {
  float x;
  float y;
  float z;
  float w;
};

static void QuaternionScreenPrintf(int x, int y, const Quaternion &q,
                                   const char *label) {
  Novice::ScreenPrintf(x, y, "%6.02f %6.02f %6.02f %6.02f : %s", q.x, q.y, q.z,
                       q.w, label);
}


// Quaternionの積
Quaternion Multiply(const Quaternion &lhs, const Quaternion rhs) {
  return Quaternion{
      lhs.w * rhs.x + lhs.x * rhs.w + lhs.y * rhs.z - lhs.z * rhs.y, // x
      lhs.w * rhs.y - lhs.x * rhs.z + lhs.y * rhs.w + lhs.z * rhs.x, // y
      lhs.w * rhs.z + lhs.x * rhs.y - lhs.y * rhs.x + lhs.z * rhs.w, // z
      lhs.w * rhs.w - lhs.x * rhs.x - lhs.y * rhs.y - lhs.z * rhs.z, // w
  };
}

// 単位Quaternionを返す
Quaternion IdentityQuaternion() { return Quaternion{0.0f, 0.0f, 0.0f, 1.0f}; }

// 共役Quaternionを返す
Quaternion Conjugate(const Quaternion &quaternion) {
  return Quaternion{-quaternion.x, -quaternion.y, -quaternion.z, quaternion.w};
}

// Quaternionのnormを返す
float Norm(const Quaternion &quaternion) {
  return std::sqrtf(quaternion.x * quaternion.x + quaternion.y * quaternion.y +
                    quaternion.z * quaternion.z + quaternion.w * quaternion.w);
}

// 正規化したQuaternionを返す
Quaternion Normalize(const Quaternion &quaternion) {
  float norm = Norm(quaternion);
  if (norm == 0.0f) {
    // 0のQuaternionは正規化できないので安全に単位を返す
    return IdentityQuaternion();
  }
  float inverse = 1.0f / norm;
  return Quaternion{quaternion.x * inverse, quaternion.y * inverse,
                    quaternion.z * inverse, quaternion.w * inverse};
}

// 逆Quaternionを返す
Quaternion Inverse(const Quaternion &quaternion) {
  float norm = Norm(quaternion);
  if (norm == 0.0f) {
    return IdentityQuaternion(); // 0の逆は作れないので安全側
  }
  float inverseNormSquared = 1.0f / (norm * norm);
  Quaternion conjugate = Conjugate(quaternion);
  return Quaternion{
      conjugate.x * inverseNormSquared, conjugate.y * inverseNormSquared,
      conjugate.z * inverseNormSquared, conjugate.w * inverseNormSquared};
}

// Windowsアプリでのエントリーポイント(main関数)
int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int) {

  // ライブラリの初期化
  Novice::Initialize(kWindowTitle, 1280, 720);

  // キー入力結果を受け取る箱
  char keys[256] = {0};
  char preKeys[256] = {0};

  Quaternion q1 = {2.0f, 3.0f, 4.0f, 1.0f};
  Quaternion q2 = {1.0f, 3.0f, 5.0f, 2.0f};
  Quaternion identity = IdentityQuaternion();
  Quaternion conj = Conjugate(q1);
  Quaternion inv = Inverse(q1);
  Quaternion normal = Normalize(q1);
  Quaternion mul1 = Multiply(q1, q2);
  Quaternion mul2 = Multiply(q2, q1);
  float norm = Norm(q1);

  int x = 0;
  int y = 0;
  int lineHeight = 20;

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

    QuaternionScreenPrintf(x, y + lineHeight * 0, identity, "Identity");
    QuaternionScreenPrintf(x, y + lineHeight * 1, conj, "Conjugate");
    QuaternionScreenPrintf(x, y + lineHeight * 2, inv, "Inverse");
    QuaternionScreenPrintf(x, y + lineHeight * 3, normal, "Normalize");
    QuaternionScreenPrintf(x, y + lineHeight * 4, mul1, "Multiply(q1, q2)");
    QuaternionScreenPrintf(x, y + lineHeight * 5, mul2, "Multiply(q2, q1)");

    // Norm だけは float なので別表示
    Novice::ScreenPrintf(x, y + lineHeight * 6, "%6.02f : Norm", norm);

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

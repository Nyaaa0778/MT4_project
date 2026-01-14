#include <Novice.h>
#include <cmath>

const char kWindowTitle[] = "LE2B_28_ヤマダ_ナオ_MT4_01_04_確認課題";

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

static inline Quaternion Conjugate(const Quaternion &q) {
  return Quaternion{-q.x, -q.y, -q.z, q.w};
}

static inline Quaternion Multiply(const Quaternion &a, const Quaternion &b) {
  // (a.x,a.y,a.z,a.w) * (b.x,b.y,b.z,b.w)
  return Quaternion{
      a.w * b.x + a.x * b.w + a.y * b.z - a.z * b.y, // x
      a.w * b.y - a.x * b.z + a.y * b.w + a.z * b.x, // y
      a.w * b.z + a.x * b.y - a.y * b.x + a.z * b.w, // z
      a.w * b.w - a.x * b.x - a.y * b.y - a.z * b.z  // w
  };
}

struct Vector3 {
  float x;
  float y;
  float z;
};

Vector3 Normalize(const Vector3 &v) {
  float length = std::sqrt(v.x * v.x + v.y * v.y + v.z * v.z);

  if (length == 0.0f) {
    return Vector3{0.0f, 0.0f, 0.0f}; // ゼロ割防止
  }

  return Vector3{v.x / length, v.y / length, v.z / length};
}

// 描画処理
static const int kColumnWidth = 60;

void VectorScreenPrintf(int x, int y, const Vector3 &vector,
                        const char *label) {
  Novice::ScreenPrintf(x, y, "%0.2f", vector.x);
  Novice::ScreenPrintf(x + kColumnWidth, y, "%0.2f", vector.y);
  Novice::ScreenPrintf(x + kColumnWidth * 2, y, "%0.2f", vector.z);
  Novice::ScreenPrintf(x + kColumnWidth * 3, y, "%s", label);
}

struct Matrix4x4 {
  float m[4][4];
};

// 行列の表示
static const int kRowHeight = 20;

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

// 任意軸回転を表すQuaternionの生成
Quaternion MakeRotateAxisAngleQuaternion(const Vector3 &axis, float angle) {
  Vector3 n = Normalize(axis); // ★ 必ず正規化（超重要）

  float half = angle * 0.5f;
  float s = sinf(half);
  float c = cosf(half);

  Quaternion q;
  q.w = c;
  q.x = n.x * s;
  q.y = n.y * s;
  q.z = n.z * s;

  return q; // 単位Quaternion
}

//ベクトルをQuaternionで回転させた結果のベクトルを求める
Vector3 RotateVector(const Vector3 &v, const Quaternion &q) {
  // v を純虚Quaternion r = (v, 0) にする
  Quaternion r{v.x, v.y, v.z, 0.0f};

  // 単位Quaternion前提：q^{-1} = q*（共役）
  Quaternion qc = Conjugate(q);

  // r' = q r q*
  Quaternion t = Multiply(q, r);
  Quaternion rp = Multiply(t, qc);

  return Vector3{rp.x, rp.y, rp.z};
}


//Quaternionから回転行列を求める
Matrix4x4 MakeRotateMatrix(const Quaternion &q) {
  const float x = q.x;
  const float y = q.y;
  const float z = q.z;
  const float w = q.w;

  Matrix4x4 R{};

  // 右手系/左手系で「回転の向き」が逆に感じることはあるけど
  // この式自体は一般的な Quaternion→回転行列（3x3）を4x4に入れたもの。
  R.m[0][0] = 1.0f - 2.0f * (y * y + z * z);
  R.m[0][1] = 2.0f * (x * y + w * z);
  R.m[0][2] = 2.0f * (x * z - w * y);
  R.m[0][3] = 0.0f;

  R.m[1][0] = 2.0f * (x * y - w * z);
  R.m[1][1] = 1.0f - 2.0f * (x * x + z * z);
  R.m[1][2] = 2.0f * (y * z + w * x);
  R.m[1][3] = 0.0f;

  R.m[2][0] = 2.0f * (x * z + w * y);
  R.m[2][1] = 2.0f * (y * z - w * x);
  R.m[2][2] = 1.0f - 2.0f * (x * x + y * y);
  R.m[2][3] = 0.0f;

  R.m[3][0] = 0.0f;
  R.m[3][1] = 0.0f;
  R.m[3][2] = 0.0f;
  R.m[3][3] = 1.0f;

  return R;
}

Vector3 Transform(const Vector3 &v, const Matrix4x4 &m) {
  Vector3 result{};
  result.x =
      v.x * m.m[0][0] + v.y * m.m[1][0] + v.z * m.m[2][0] + 1.0f * m.m[3][0];
  result.y =
      v.x * m.m[0][1] + v.y * m.m[1][1] + v.z * m.m[2][1] + 1.0f * m.m[3][1];
  result.z =
      v.x * m.m[0][2] + v.y * m.m[1][2] + v.z * m.m[2][2] + 1.0f * m.m[3][2];
  return result;
}



// Windowsアプリでのエントリーポイント(main関数)
int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int) {

  // ライブラリの初期化
  Novice::Initialize(kWindowTitle, 1280, 720);

  // キー入力結果を受け取る箱
  char keys[256] = {0};
  char preKeys[256] = {0};

  Quaternion rotation = MakeRotateAxisAngleQuaternion(
      Normalize(Vector3{1.0f, 0.4f, -0.2f}), 0.45f);
  Vector3 pointY ={2.1f, -0.9f, 1.3f};
  Matrix4x4 rotateMatrix = MakeRotateMatrix(rotation);
  Vector3 rotateByQuaternion = RotateVector(pointY, rotation);
  Vector3 rotateByMatrix = Transform(pointY, rotateMatrix);

  int x = 0;
  int y = 0;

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

    QuaternionScreenPrintf(x, y + kRowHeight * 0, rotation, "rotation");
    MatrixScreenPrintf(x, y + kRowHeight * 1, rotateMatrix, "rotateMatrix");
    VectorScreenPrintf(x, y + kRowHeight * 7, rotateByQuaternion,
                       " : rotateByQuaternion");
    VectorScreenPrintf(x, y + kRowHeight * 8, rotateByMatrix, " : rotateByMatrix");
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

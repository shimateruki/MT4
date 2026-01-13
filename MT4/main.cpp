#include <Novice.h>
#include <cmath>
#include <cstdio>

const char kWindowTitle[] = "LE2A_xx_YourName_MT4_01_03"; 

// ==========================================
// 構造体定義
// ==========================================

struct Vector3 {
	float x, y, z;
};

// Quaternion構造体
struct Quaternion {
	float x, y, z, w;
};



// Quaternionの積
Quaternion Multiply(const Quaternion& lhs, const Quaternion& rhs) {
	return {
		lhs.w * rhs.x + lhs.x * rhs.w + lhs.y * rhs.z - lhs.z * rhs.y, // x
		lhs.w * rhs.y - lhs.x * rhs.z + lhs.y * rhs.w + lhs.z * rhs.x, // y
		lhs.w * rhs.z + lhs.x * rhs.y - lhs.y * rhs.x + lhs.z * rhs.w, // z
		lhs.w * rhs.w - lhs.x * rhs.x - lhs.y * rhs.y - lhs.z * rhs.z  // w
	};
}

// 単位Quaternionを返す
Quaternion IdentityQuaternion() {
	return { 0.0f, 0.0f, 0.0f, 1.0f };
}

// 共役Quaternionを返す
Quaternion Conjugate(const Quaternion& quaternion) {
	return { -quaternion.x, -quaternion.y, -quaternion.z, quaternion.w };
}

// Quaternionのnormを返す
float Norm(const Quaternion& quaternion) {
	return sqrtf(
		quaternion.x * quaternion.x +
		quaternion.y * quaternion.y +
		quaternion.z * quaternion.z +
		quaternion.w * quaternion.w
	);
}

// 正規化したQuaternionを返す
Quaternion Normalize(const Quaternion& quaternion) {
	float len = Norm(quaternion);
	if (len != 0.0f) {
		return {
			quaternion.x / len,
			quaternion.y / len,
			quaternion.z / len,
			quaternion.w / len
		};
	}
	return quaternion;
}

// 逆Quaternionを返す
Quaternion Inverse(const Quaternion& quaternion) {
	float norm = Norm(quaternion);
	float normSquared = norm * norm;

	// 共役をノルムの2乗で割る
	if (normSquared != 0.0f) {
		Quaternion conj = Conjugate(quaternion);
		return {
			conj.x / normSquared,
			conj.y / normSquared,
			conj.z / normSquared,
			conj.w / normSquared
		};
	}
	// ゼロ除算回避
	return { 0.0f, 0.0f, 0.0f, 0.0f };
}

// ==========================================
// デバッグ表示用関数
// ==========================================
static const int kRowHeight = 20;
static const int kColumnWidth = 60;

void QuaternionScreenPrintf(int x, int y, const Quaternion& vector, const char* label) {
	Novice::ScreenPrintf(x, y, "%6.2f  %6.2f  %6.2f  %6.2f  : %s",
		vector.x, vector.y, vector.z, vector.w, label);
}

// ==========================================
// WinMain
// ==========================================
int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int) {

	// ライブラリの初期化
	Novice::Initialize(kWindowTitle, 1280, 720);

	char keys[256] = { 0 };
	char preKeys[256] = { 0 };

	while (Novice::ProcessMessage() == 0) {
		Novice::BeginFrame();
		memcpy(preKeys, keys, 256);
		Novice::GetHitKeyStateAll(keys);

		///
		/// ↓更新処理ここから
		///

		// 課題のスライドにある通りの動作確認コード
		Quaternion q1 = { 2.0f, 3.0f, 4.0f, 1.0f };
		Quaternion q2 = { 1.0f, 3.0f, 5.0f, 2.0f };

		Quaternion identity = IdentityQuaternion();
		Quaternion conj = Conjugate(q1);
		Quaternion inv = Inverse(q1);
		Quaternion normal = Normalize(q1);

		Quaternion mul1 = Multiply(q1, q2);
		Quaternion mul2 = Multiply(q2, q1);

		float norm = Norm(q1);

		///
		/// ↑更新処理ここまで
		///

		///
		/// ↓描画処理ここから
		///

		// スライド右側の実行結果例に合わせて表示
		QuaternionScreenPrintf(0, kRowHeight * 0, identity, "Identity");
		QuaternionScreenPrintf(0, kRowHeight * 1, conj, "Conjugate");
		QuaternionScreenPrintf(0, kRowHeight * 2, inv, "Inverse");
		QuaternionScreenPrintf(0, kRowHeight * 3, normal, "Normalize");
		QuaternionScreenPrintf(0, kRowHeight * 4, mul1, "Multiply(q1, q2)");
		QuaternionScreenPrintf(0, kRowHeight * 5, mul2, "Multiply(q2, q1)");

		Novice::ScreenPrintf(0, kRowHeight * 6, "%6.2f                      : Norm", norm);

		///
		/// ↑描画処理ここまで
		///

		Novice::EndFrame();

		if (preKeys[DIK_ESCAPE] == 0 && keys[DIK_ESCAPE] != 0) {
			break;
		}
	}

	Novice::Finalize();
	return 0;
}
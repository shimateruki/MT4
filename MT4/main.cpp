#define NOMINMAX
#include <Novice.h>
#include <cmath>
#include <cstdio>
#include <algorithm>

const char kWindowTitle[] = "MT4_01_05";

// ==========================================
// 構造体定義
// ==========================================

struct Vector3 {
	float x, y, z;
};

struct Matrix4x4 {
	float m[4][4];
};

struct Quaternion {
	float x, y, z, w;
};

// ==========================================
// 算術演算・補助関数
// ==========================================

// ベクトルの正規化
Vector3 Normalize(const Vector3& v) {
	float length = sqrtf(v.x * v.x + v.y * v.y + v.z * v.z);
	if (length != 0.0f) {
		return { v.x / length, v.y / length, v.z / length };
	}
	return v;
}

// Quaternionの積
Quaternion Multiply(const Quaternion& lhs, const Quaternion& rhs) {
	return {
		lhs.w * rhs.x + lhs.x * rhs.w + lhs.y * rhs.z - lhs.z * rhs.y,
		lhs.w * rhs.y - lhs.x * rhs.z + lhs.y * rhs.w + lhs.z * rhs.x,
		lhs.w * rhs.z + lhs.x * rhs.y - lhs.y * rhs.x + lhs.z * rhs.w,
		lhs.w * rhs.w - lhs.x * rhs.x - lhs.y * rhs.y - lhs.z * rhs.z
	};
}

// 共役Quaternion
Quaternion Conjugate(const Quaternion& quaternion) {
	return { -quaternion.x, -quaternion.y, -quaternion.z, quaternion.w };
}

// Quaternionの内積
float Dot(const Quaternion& q0, const Quaternion& q1) {
	return q0.x * q1.x + q0.y * q1.y + q0.z * q1.z + q0.w * q1.w;
}

// 1. 任意軸回転を表すQuaternionの生成
Quaternion MakeRotateAxisAngleQuaternion(const Vector3& axis, float angle) {
	Vector3 nAxis = Normalize(axis);
	float sinHalf = sinf(angle / 2.0f);
	float cosHalf = cosf(angle / 2.0f);

	return {
		nAxis.x * sinHalf,
		nAxis.y * sinHalf,
		nAxis.z * sinHalf,
		cosHalf
	};
}

// 2. 球面線形補間 (Slerp)
Quaternion Slerp(const Quaternion& q0, const Quaternion& q1, float t) {
	Quaternion q0_temp = q0;
	float dot = Dot(q0_temp, q1);

	// 最短経路を通るための反転処理
	if (dot < 0.0f) {
		q0_temp = { -q0_temp.x, -q0_temp.y, -q0_temp.z, -q0_temp.w };
		dot = -dot;
	}

	// なす角を求める
	float theta = std::acos(std::min(1.0f, dot));

	float scale0, scale1;
	// 二つの回転が非常に近い場合は線形補間に切り替えて0除算を避ける
	if (dot > 0.9995f) {
		scale0 = 1.0f - t;
		scale1 = t;
	} else {
		float sinTheta = std::sin(theta);
		scale0 = std::sin((1.0f - t) * theta) / sinTheta;
		scale1 = std::sin(t * theta) / sinTheta;
	}

	return {
		scale0 * q0_temp.x + scale1 * q1.x,
		scale0 * q0_temp.y + scale1 * q1.y,
		scale0 * q0_temp.z + scale1 * q1.z,
		scale0 * q0_temp.w + scale1 * q1.w
	};
}

// ==========================================
// デバッグ表示関数
// ==========================================
static const int kRowHeight = 20;

void QuaternionScreenPrintf(int x, int y, const Quaternion& q, const char* label) {
	Novice::ScreenPrintf(x, y, "%6.2f  %6.2f  %6.2f  %6.2f  : %s",
		q.x, q.y, q.z, q.w, label);
}

// ==========================================
// WinMain
// ==========================================
int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int) {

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

		// スライドの「実行結果例」と同じパラメータ
		Quaternion rotation0 = MakeRotateAxisAngleQuaternion({ 0.71f, 0.71f, 0.0f }, 0.3f);
		Quaternion rotation1 = MakeRotateAxisAngleQuaternion({ 0.71f, 0.0f, 0.71f }, 3.141592f);

		// 指定された各時間(t)での補間結果
		Quaternion interpolate0 = Slerp(rotation0, rotation1, 0.0f);
		Quaternion interpolate1 = Slerp(rotation0, rotation1, 0.3f);
		Quaternion interpolate2 = Slerp(rotation0, rotation1, 0.5f);
		Quaternion interpolate3 = Slerp(rotation0, rotation1, 0.7f);
		Quaternion interpolate4 = Slerp(rotation0, rotation1, 1.0f);

		///
		/// ↑更新処理ここまで
		///

		///
		/// ↓描画処理ここから
		///

		QuaternionScreenPrintf(0, kRowHeight * 0, interpolate0, "interpolate0, Slerp(q0, q1, 0.0f)");
		QuaternionScreenPrintf(0, kRowHeight * 1, interpolate1, "interpolate1, Slerp(q0, q1, 0.3f)");
		QuaternionScreenPrintf(0, kRowHeight * 2, interpolate2, "interpolate2, Slerp(q0, q1, 0.5f)");
		QuaternionScreenPrintf(0, kRowHeight * 3, interpolate3, "interpolate3, Slerp(q0, q1, 0.7f)");
		QuaternionScreenPrintf(0, kRowHeight * 4, interpolate4, "interpolate4, Slerp(q0, q1, 1.0f)");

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
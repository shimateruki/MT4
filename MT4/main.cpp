#include <Novice.h>
#include <cmath>
#include <cstdio>

const char kWindowTitle[] = "MT4";

struct Vector3 {
	float x, y, z;
};

struct Matrix4x4 {
	float m[4][4];
};

// ベクトル演算の補助関数
// 加算
Vector3 Add(const Vector3& v1, const Vector3& v2) {
	return { v1.x + v2.x, v1.y + v2.y, v1.z + v2.z };
}
// 減算
Vector3 Subtract(const Vector3& v1, const Vector3& v2) {
	return { v1.x - v2.x, v1.y - v2.y, v1.z - v2.z };
}
// 逆ベクトル
Vector3 Negate(const Vector3& v) {
	return { -v.x, -v.y, -v.z };
}

// 内積
float Dot(const Vector3& v1, const Vector3& v2) {
	return v1.x * v2.x + v1.y * v2.y + v1.z * v2.z;
}

// 外積
Vector3 Cross(const Vector3& v1, const Vector3& v2) {
	return {
		v1.y * v2.z - v1.z * v2.y,
		v1.z * v2.x - v1.x * v2.z,
		v1.x * v2.y - v1.y * v2.x
	};
}

// ベクトルの正規化
Vector3 Normalize(const Vector3& v) {
	float length = sqrtf(v.x * v.x + v.y * v.y + v.z * v.z);
	if (length != 0.0f) {
		return { v.x / length, v.y / length, v.z / length };
	}
	return v;
}

// 単位行列の作成
Matrix4x4 MakeIdentity4x4() {
	Matrix4x4 result;
	for (int i = 0; i < 4; ++i) {
		for (int j = 0; j < 4; ++j) {
			result.m[i][j] = (i == j) ? 1.0f : 0.0f;
		}
	}
	return result;
}

// 軸回転行列関数 (既存の関数)
Matrix4x4 MakeRotateAxisAngle(const Vector3& axis, float angle) {
	float c = cosf(angle);
	float s = sinf(angle);
	float t = 1.0f - c;

	float x = axis.x;
	float y = axis.y;
	float z = axis.z;

	Matrix4x4 result;

	// 1行目
	result.m[0][0] = t * x * x + c;
	result.m[0][1] = t * x * y + z * s;
	result.m[0][2] = t * x * z - y * s;
	result.m[0][3] = 0.0f;

	// 2行目
	result.m[1][0] = t * x * y - z * s;
	result.m[1][1] = t * y * y + c;
	result.m[1][2] = t * y * z + x * s;
	result.m[1][3] = 0.0f;

	// 3行目
	result.m[2][0] = t * x * z + y * s;
	result.m[2][1] = t * y * z - x * s;
	result.m[2][2] = t * z * z + c;
	result.m[2][3] = 0.0f;

	// 4行目
	result.m[3][0] = 0.0f;
	result.m[3][1] = 0.0f;
	result.m[3][2] = 0.0f;
	result.m[3][3] = 1.0f;

	return result;
}

// ==========================================
// ある方向からある方向への回転行列を作成
// ==========================================
Matrix4x4 DirectionToDirection(const Vector3& from, const Vector3& to) {
	Vector3 u = Normalize(from);
	Vector3 v = Normalize(to);

	// 内積を使って角度（コサイン）を求める
	float dot = Dot(u, v);

	// 外積を使って回転軸を求める
	Vector3 axis = Cross(u, v);

	if (dot >= 1.0f - 1.0e-5f) {
		return MakeIdentity4x4();
	}
	if (dot <= -1.0f + 1.0e-5f) {
		Vector3 tempAxis = { 0.0f, 0.0f, 1.0f }; // Z軸を第一候補に

		// もし入力ベクトル自体がZ軸に近い場合は、X軸を使う
		if (fabsf(u.z) > 0.99f) {
			tempAxis = { 1.0f, 0.0f, 0.0f };
		}

		// 垂直なベクトルを計算して正規化
		axis = Normalize(Cross(u, tempAxis));

		// 180度(PI)回転させる
		return MakeRotateAxisAngle(axis, 3.14159265f);
	}

	axis = Normalize(axis);
	float angle = acosf(dot);

	return MakeRotateAxisAngle(axis, angle);
}

// 行列表示用
static const int kRowHeight = 20;
static const int kColumnWidth = 60;

void MatrixScreenPrintf(int x, int y, const Matrix4x4& matrix, const char* label) {
	Novice::ScreenPrintf(x, y, "%s", label);
	for (int row = 0; row < 4; ++row) {
		for (int column = 0; column < 4; ++column) {
			Novice::ScreenPrintf(
				x + column * kColumnWidth,
				y + (row + 1) * kRowHeight,
				"%6.3f",
				matrix.m[row][column]
			);
		}
	}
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

		Vector3 from0 = Normalize({ 1.0f, 0.7f, 0.5f });
		Vector3 to0 = Negate(from0); 
		Vector3 from1 = Normalize({ -0.6f, 0.9f, 0.2f });
		Vector3 to1 = Normalize({ 0.4f, 0.7f, -0.5f });
		Matrix4x4 rotateMatrix0 = DirectionToDirection(
			Normalize({ 1.0f, 0.0f, 0.0f }),
			Normalize({ -1.0f, 0.0f, 0.0f })
		);
		Matrix4x4 rotateMatrix1 = DirectionToDirection(from0, to0);

		Matrix4x4 rotateMatrix2 = DirectionToDirection(from1, to1);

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

		Novice::EndFrame();

		if (preKeys[DIK_ESCAPE] == 0 && keys[DIK_ESCAPE] != 0) {
			break;
		}
	}

	Novice::Finalize();
	return 0;
}
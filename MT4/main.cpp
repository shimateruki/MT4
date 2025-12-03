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



// ベクトルの正規化
Vector3 Normalize(const Vector3& v) {
	float length = sqrtf(v.x * v.x + v.y * v.y + v.z * v.z);
	if (length != 0.0f) {
		return { v.x / length, v.y / length, v.z / length };
	}
	return v;
}

// 軸回転行列関数
Matrix4x4 MakeRotateAxisAngle(const Vector3& axis, float angle) {
	float c = cosf(angle);
	float s = sinf(angle);
	float t = 1.0f - c;

	//コードの省略のための変数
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

// 行列の数値を画面に表示するデバッグ関数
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

	// ライブラリの初期化
	Novice::Initialize(kWindowTitle, 1280, 720);

	// キー入力結果を受け取る箱
	char keys[256] = { 0 };
	char preKeys[256] = { 0 };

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

		// 軸ベクトルを定義して正規化
		Vector3 axis = Normalize({ 1.0f, 1.0f, 1.0f });
		//角度を設定 
		float angle = 0.44f;

		// 回転行列 
		Matrix4x4 rotateMatrix = MakeRotateAxisAngle(axis, angle);

		///
		/// ↑更新処理ここまで
		///

		///
		/// ↓描画処理ここから
		///

		// 4. 結果を画面表示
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
#pragma once
//----------------------------------------------------------------------------------
//	フィルタプラグイン ヘッダーファイル for AviUtl ExEdit2
//	By ＫＥＮくん
//----------------------------------------------------------------------------------

//	フィルタプラグインは下記の関数を外部公開すると呼び出されます
//
//	フィルタ構造体のポインタを渡す関数 (必須)
//		FILTER_PLUGIN_TABLE* GetFilterPluginTable(void)
//
//	必要とする本体バージョン番号取得関数 (任意)
//		DWORD RequiredVersion() ※必要な本体のバージョン番号を返却します
//
//	プラグインDLL初期化関数 (任意)
//		bool InitializePlugin(DWORD version) ※versionは本体のバージョン番号
// 
//	プラグインDLL終了関数 (任意)
//		void UninitializePlugin()
// 
//	ログ出力機能初期化関数 (任意) ※logger2.h
//		void InitializeLogger(LOG_HANDLE* logger)
// 
//	設定関連機能初期化関数 (任意) ※config2.h
//		void InitializeConfig(CONFIG_HANDLE* config)
//
//	キャッシュ関連機能初期化関数 ※cache2.h
//		void InitializeCache(CACHE_HANDLE* cache)

//----------------------------------------------------------------------------------

// d3d11.h向けの前方宣言 ※includeしないで良いように定義
struct ID3D11Texture2D;
struct ID3D11BlendState;
struct ID3D11SamplerState;
struct IDWriteFont;
// DirectXMath.h向けの前方宣言
namespace DirectX {
	struct XMMATRIX;
}

// plugin2.hに定義されています
struct EDIT_SECTION;

// オブジェクトハンドル
typedef void* OBJECT_HANDLE;
// エフェクトハンドル
typedef void* EFFECT_HANDLE;

// RGBA32bit構造体
struct PIXEL_RGBA {
	unsigned char r, g, b, a;
	PIXEL_RGBA() = default;
	constexpr PIXEL_RGBA(unsigned char r, unsigned char g, unsigned char b, unsigned char a = 255) : r(r), g(g), b(b), a(a) {}
	static constexpr PIXEL_RGBA FROM_CODE(int code) {
		return PIXEL_RGBA{ static_cast<unsigned char>((code >> 16) & 0xff), static_cast<unsigned char>((code >> 8) & 0xff), static_cast<unsigned char>(code & 0xff), 255 };
	}
};

// XYZ構造体
struct VECTOR_XYZ {
	float x, y, z;
	VECTOR_XYZ() = default;
	constexpr VECTOR_XYZ(float x, float y, float z) : x(x), y(y), z(z) {}
};

//----------------------------------------------------------------------------------

// 各項目の設定名はフィルタ毎にユニークにする必要があります。(設定値が保存される項目のみ)
// 設定名を'yyy::xxx'のように指定すると最後の'::'以降の'xxx'の部分のみ設定画面で表示される形に出来ます。

// トラックバー項目構造体
// 例：FILTER_ITEM_TRACK track = { L"数値", 100.0, 0.0, 1000.0, 0.01 };
struct FILTER_ITEM_TRACK {
	FILTER_ITEM_TRACK(LPCWSTR name, double value, double s, double e, double step = 1.0, LPCWSTR zero_display = nullptr, double slider_ratio = 1.0)
		: name(name), value(value), s(s), e(e), step(step), zero_display(zero_display), slider_ratio(slider_ratio) {}
	LPCWSTR type = L"track2";	// 設定の種別 ※以前の"track"種別も互換対応されます
	LPCWSTR name;				// 設定名
	double value;				// 設定値 (フィルタ処理の呼び出し時に現在の値に更新されます)
	const double s, e;			// 設定値の最小、最大
	const double step;			// 設定値の単位( 1.0 / 0.1 / 0.01 / 0.001 ) ※0.0001以下も指定出来ますが最大最小値の範囲に応じて調整されます
	LPCWSTR zero_display;		// ゼロ値名称 (設定値が0の時にトラックバーに表示する文字列)
	const double slider_ratio;	// 操作倍率 (設定値の範囲に対してのトラックバー操作範囲の倍率)
};

// トラックバーグループ項目構造体
// 例：FILTER_ITEM_TRACK_GROUP trackGroup = { L"Group", tracks };
//     FILTER_ITEM_TRACK track0 = { ... }
//     FILTER_ITEM_TRACK track1 = { ... }
//     FILTER_ITEM_TRACK* tracks[] = { &track0, &track1, nullptr };
struct FILTER_ITEM_TRACK_GROUP {
	FILTER_ITEM_TRACK_GROUP(LPCWSTR name, FILTER_ITEM_TRACK** tracks) : name(name), tracks(tracks) {}
	LPCWSTR type = L"trackgroup";	// 設定の種別
	LPCWSTR name;					// 設定名
	FILTER_ITEM_TRACK** tracks;		// トラックバー項目グループ (FILTER_ITEM_TRACKポインタを列挙してnull終端したリストへのポインタ) ※2か3項目のみ
};

// チェックボックス項目構造体
// 例：FILTER_ITEM_CHECK check = { L"チェック", false };
struct FILTER_ITEM_CHECK {
	FILTER_ITEM_CHECK(LPCWSTR name, bool value) : name(name), value(value) {}
	LPCWSTR type = L"check";	// 設定の種別
	LPCWSTR name;				// 設定名
	bool value;					// 設定値 (フィルタ処理の呼び出し時に現在の値に更新されます)
};

// チェックボックス(セクション毎)項目構造体
// 例：FILTER_ITEM_CHECK_SECTION check = { L"チェック", false };
struct FILTER_ITEM_CHECK_SECTION {
	FILTER_ITEM_CHECK_SECTION(LPCWSTR name, bool value, bool multi_section = true) : name(name), value(value), multi_section(multi_section) {}
	LPCWSTR type = L"checksection2";	// 設定の種別 ※以前の"checksection"種別も互換対応されます
	LPCWSTR name;						// 設定名
	bool value;							// 設定値 (フィルタ処理の呼び出し時に現在の値に更新されます)
	const bool multi_section;			// セクション毎設定の初期値
};

// 色選択項目構造体
// 例：FILTER_ITEM_COLOR color = { L"色", 0, PIXEL_RGBA::FROM_CODE(0xffffff) };
struct FILTER_ITEM_COLOR {
	union VALUE { // 設定値の色
		int code;
		struct { unsigned char b, g, r, a; };
		constexpr VALUE(PIXEL_RGBA color) : r(color.r), g(color.g), b(color.b), a(color.a) {}
		inline PIXEL_RGBA get_color() const { return PIXEL_RGBA(r, g, b, a); }
	};
	FILTER_ITEM_COLOR(LPCWSTR name, int flag, PIXEL_RGBA color, bool is_undefined = false)
		: name(name), flag(flag), value(color), is_undefined(is_undefined) {}
	FILTER_ITEM_COLOR(LPCWSTR name, int code) : name(name), value(PIXEL_RGBA::FROM_CODE(code)), flag(0), is_undefined(false) {} // ※互換対応
	LPCWSTR type = L"color2";	// 設定の種別 ※以前の"color"種別も互換対応されます
	LPCWSTR name;				// 設定名
	VALUE value;				// 設定値 (フィルタ処理の呼び出し時に現在の値に更新されます)
	const int flag;				// 設定のフラグ
	static constexpr int FLAG_USE_UNDEFINED		= 1; // 未指定を利用するか？
	static constexpr int FLAG_USE_ALPHA_CHANNEL	= 8; // アルファ値を利用するか？
	bool is_undefined;			// 色が未設定か？ (FLAG_USE_UNDEFINEDの場合はフィルタ処理の呼び出し時に更新されます)
};

// 色リスト項目構造体
// 設定値の色の最大数をテンプレート引数で指定出来ます。
// 設定名は"|"区切りで2個目以降の項目名を指定出来ます。※最大数より少ない場合は最後の項目名になります。
// デフォルトの設定値は可変引数で指定出来ます。
// 例：FILTER_ITEM_COLOR_LIST<8> colorlist = { L"基準色|中間色", 0, PIXEL_RGBA::FROM_CODE(0xffffff) };
struct FILTER_ITEM_COLOR_LIST_FLAG {
	static constexpr int USE_UNDEFINED		= 1; // 未指定を利用するか？
	static constexpr int USE_POSITION		= 2; // 色の位置を利用するか？
	static constexpr int FIXED_COLOR_NUM	= 4; // 色の数を固定するか？
	static constexpr int USE_ALPHA_CHANNEL	= 8; // アルファ値を利用するか？
};
template <std::size_t N>
struct FILTER_ITEM_COLOR_LIST {
	struct VALUE { // 設定値
		VALUE(PIXEL_RGBA color = PIXEL_RGBA{ 0, 0, 0, 255 }) : color(color), position(0), is_undefined(0) {}
		PIXEL_RGBA color;				// 設定色
		unsigned int position:31;		// 位置(0〜10000)
		unsigned int is_undefined:1;	// 色が未設定か？
		inline float get_position() const { return position / 100.0f; } // 0.0〜100.0の値で位置を取得
	};
	template <typename... Args>
	FILTER_ITEM_COLOR_LIST(LPCWSTR name, int flag, Args... args)
		: name(name), flag(flag), value{ static_cast<VALUE>(args)... }, num(sizeof...(args)), max_num(N) {}
	LPCWSTR type = L"colorlist";	// 設定の種別
	LPCWSTR name;					// 設定名
	const int flag;					// 設定のフラグ (FILTER_ITEM_COLOR_LIST_FLAG)
	const int max_num;				// 設定値の最大数
	int num;						// 設定値の数 (フィルタ処理の呼び出し時に現在の値に更新されます)
	VALUE value[N];					// 設定値 (フィルタ処理の呼び出し時に現在の値に更新されます)
};

// 選択リスト項目構造体
// 例：FILTER_ITEM_SELECT::ITEM list[] = { { L"項目1", 1 }, { L"項目2", 2 }, { L"項目3", 3 }, { nullptr } };
//     FILTER_ITEM_SELECT selectItem = { L"選択", 1, list };
struct FILTER_ITEM_SELECT {
	struct ITEM {		// 選択肢項目
		LPCWSTR name;	// 選択肢の名前
		int value;		// 選択肢の値
	};
	FILTER_ITEM_SELECT(LPCWSTR name, int value, ITEM* list) : name(name), value(value), list(list) {}
	LPCWSTR type = L"select";	// 設定の種別
	LPCWSTR name;				// 設定名
	int value;					// 設定値 (フィルタ処理の呼び出し時に現在の値に更新されます)
	ITEM* list;					// 選択肢リスト (ITEMを列挙して名前がnullのITEMで終端したリストへのポインタ)
};

// フォント選択項目構造体
// 例：FILTER_ITEM_FONT font = { L"フォント", L"MS UI Gothic" };
struct FILTER_ITEM_FONT {
	FILTER_ITEM_FONT(LPCWSTR name, LPCWSTR value) : name(name), value(value) {}
	LPCWSTR type = L"font";		// 設定の種別
	LPCWSTR name;				// 設定名
	LPCWSTR value;				// 設定値 (フィルタ処理の呼び出し時に現在の値のポインタに更新されます)
};

// 図形選択項目構造体
// 例：FILTER_ITEM_FIGURE figure = { L"図形", L"三角形" };
struct FILTER_ITEM_FIGURE {
	FILTER_ITEM_FIGURE(LPCWSTR name, LPCWSTR value) : name(name), value(value) {}
	LPCWSTR type = L"figure";	// 設定の種別
	LPCWSTR name;				// 設定名
	LPCWSTR value;				// 設定値 (フィルタ処理の呼び出し時に現在の値のポインタに更新されます)
};

// ファイル選択項目構造体
// 例：FILTER_ITEM_FILE file = { L"ファイル", L"", L"AviFile (*.avi)\0*.avi\0" };
struct FILTER_ITEM_FILE {
	FILTER_ITEM_FILE(LPCWSTR name, LPCWSTR value, LPCWSTR filefilter) : name(name), value(value), filefilter(filefilter) {}
	LPCWSTR type = L"file";		// 設定の種別
	LPCWSTR name;				// 設定名
	LPCWSTR value;				// 設定値 (フィルタ処理の呼び出し時に現在の値のポインタに更新されます)
	LPCWSTR filefilter;			// ファイルフィルタ
};

// 汎用データ項目構造体 (設定が表示されない項目になります)
// フィルタ処理関数内でvalueの参照先データを更新することが出来ます
// ※Undoポイントの作成や編集済みフラグの設定はされません
// ※保存済みの汎用データが空の場合はデフォルト値に初期化されます
// フィルタ処理関数内のset_filter_item_data_size()関数でデータのサイズを変更出来ます
// 例：struct Data {
//       int   item1 = 1;
//       float item2 = 2.0f;
//     };
//     FILTER_ITEM_DATA<Data> data = { L"データ" };
template<typename T>
struct FILTER_ITEM_DATA {
	FILTER_ITEM_DATA(LPCWSTR name) : name(name), size(sizeof(T)), value(&default_value) {}
	LPCWSTR type = L"data";		// 設定の種別
	LPCWSTR name;				// 設定名
	T* value;					// 汎用データのポインタ (フィルタ処理の呼び出し時に現在の汎用データのポインタに更新されます)
	int size;					// 汎用データのサイズ (フィルタ処理の呼び出し時に現在の汎用データのサイズに更新されます) ※16KB以下
	T default_value;			// デフォルト値 (Tの定義でデフォルト値を指定しておく)
};
// 型を指定しない場合の定義 ※初期は空のデータ
template<>
struct FILTER_ITEM_DATA<void> {
	FILTER_ITEM_DATA(LPCWSTR name) : name(name) {}
	LPCWSTR type = L"data";		// 設定の種別
	LPCWSTR name;				// 設定名
	void* value = nullptr;		// 汎用データのポインタ (フィルタ処理の呼び出し時に現在の汎用データのポインタに更新されます)
	int size = 0;				// 汎用データのサイズ (フィルタ処理の呼び出し時に現在の汎用データのサイズに更新されます)
};

// 設定グループ項目構造体
// 自身以降の設定項目をグループ化することが出来ます
// ※設定名を空にするとグループの終端を定義することが出来ます
// 例：FILTER_ITEM_GROUP group = { L"座標" };
struct FILTER_ITEM_GROUP {
	FILTER_ITEM_GROUP(LPCWSTR name, bool default_visible = true) : name(name), default_visible(default_visible) {}
	LPCWSTR type = L"group";	// 設定の種別
	LPCWSTR name;				// 設定名
	const bool default_visible;	// デフォルトの表示状態
};

// ボタン項目構造体
// ボタンを押すとコールバック関数が呼ばれます ※plugin2.hの編集のコールバック関数と同様な形になります
// 例：FILTER_ITEM_BUTTON button = { L"初期化", [](EDIT_SECTION* edit, OBJECT_HANDLE object, LPCWSTR effect, LPCWSTR item) {
//        /* ボタンを押した時の処理 (引数はEDIT_SECTION::get_object_item_value()の引数と同じ形式になります) */
//     } };
struct FILTER_ITEM_BUTTON {
	FILTER_ITEM_BUTTON(LPCWSTR name, void (*callback)(EDIT_SECTION* edit, OBJECT_HANDLE object, LPCWSTR effect, LPCWSTR item))
		: name(name), callback2(callback) {}
	FILTER_ITEM_BUTTON(LPCWSTR name, void (*callback)(EDIT_SECTION* edit)) : name(name), callback(callback) {} // ※互換対応
	LPCWSTR type = L"button";			// 設定の種別
	LPCWSTR name;						// 設定名
	void (*callback)(EDIT_SECTION*) = nullptr; // ボタンを押した時のコールバック関数 (呼び出し時に各設定項目の設定値が更新されます)
	void (*callback2)(EDIT_SECTION*, OBJECT_HANDLE, LPCWSTR, LPCWSTR) = nullptr; // 同上
};

// 文字列項目構造体 ※1行の文字列
// 例：FILTER_ITEM_STRING string = { L"文字列", L"" };
struct FILTER_ITEM_STRING {
	FILTER_ITEM_STRING(LPCWSTR name, LPCWSTR value) : name(name), value(value) {}
	LPCWSTR type = L"string";	// 設定の種別
	LPCWSTR name;				// 設定名
	LPCWSTR value;				// 設定値 (フィルタ処理の呼び出し時に現在の値のポインタに更新されます)
};

// テキスト項目構造体 ※複数行の文字列
// 例：FILTER_ITEM_TEXT text = { L"テキスト", L"" };
struct FILTER_ITEM_TEXT {
	FILTER_ITEM_TEXT(LPCWSTR name, LPCWSTR value) : name(name), value(value) {}
	LPCWSTR type = L"text";		// 設定の種別
	LPCWSTR name;				// 設定名
	LPCWSTR value;				// 設定値 (フィルタ処理の呼び出し時に現在の値のポインタに更新されます)
};

// フォルダ選択項目構造体
// 例：FILTER_ITEM_FOLDER folder = { L"フォルダ", L"" };
struct FILTER_ITEM_FOLDER {
	FILTER_ITEM_FOLDER(LPCWSTR name, LPCWSTR value) : name(name), value(value) {}
	LPCWSTR type = L"folder";	// 設定の種別
	LPCWSTR name;				// 設定名
	LPCWSTR value;				// 設定値 (フィルタ処理の呼び出し時に現在の値のポインタに更新されます)
};

// セパレーター項目構造体
// 例：FILTER_ITEM_SEPARATOR separator = { L"中心座標" };
struct FILTER_ITEM_SEPARATOR {
	FILTER_ITEM_SEPARATOR(LPCWSTR name) : name(name) {}
	LPCWSTR type = L"separator";	// 設定の種別
	LPCWSTR name;					// 設定名
};

// 非表示条件項目構造体
// 非表示条件を満たした項目を非表示にすることが出来ます
// 例：FILTER_ITEM_HIDE_RULE hide = { L"ファイル", L"チェック", FILTER_ITEM_HIDE_RULE::OPERATOR::EQUAL, 0 };
struct FILTER_ITEM_HIDE_RULE {
	enum class OPERATOR {
		EQUAL		= 0, // == (等しい)
		NOT_EQUAL	= 1, // != (等しくない)
		GREATER		= 2, // > (より大きい)
		LESS		= 3, // < (より小さい)
	};
	FILTER_ITEM_HIDE_RULE(LPCWSTR name, LPCWSTR condition_name, OPERATOR condition_operator = OPERATOR::EQUAL, int condition_value = 0)
		: name(name), condition_name(condition_name), condition_operator(condition_operator), condition_value(condition_value) {}
	LPCWSTR type = L"hiderule";			// 設定の種別
	LPCWSTR name;						// 非表示にする設定名 ※設定値を持つ項目,設定グループ項目,セパレーター項目
	LPCWSTR condition_name;				// 非表示の条件の設定名
										// チェックボックス項目,リスト選択項目,ファイル選択項目,フォルダ選択項目
										// ※セクション毎のチェックボックスはセクション毎が有効の場合は2を返却(0/1/2)
										// ※ファイル,フォルダ選択項目は選択されているかを返却(0/1)
										// ※nullptrを指定した場合は常に非表示
										// ※"filter"を指定した場合はフィルタオブジェクトかを返却(0/1)
										// ※"input"を指定した場合はオブジェクト入力項目種別(0=対象外/1=画像用/2=音声用/3=画像・音声対応)
										// ※"output"を指定した場合はオブジェクト出力項目種別(0=対象外/1=画像用/2=音声用/3=画像・音声対応)
	const OPERATOR condition_operator;	// 非表示の条件の比較種別
	const int condition_value;			// 非表示の条件の比較値
};

//----------------------------------------------------------------------------------

// 頂点データ構造体(描画色)
// { x, y, z, r, g, b, a }
struct VERTEX_COLOR {
	float x, y, z;		// 頂点座標
	float r, g, b, a;	// 頂点の色(0.0〜1.0の乗算済みα)
};

// 頂点データ構造体(描画色、法線)
// { x, y, z, r, g, b, a, vx, vy, vz }
struct VERTEX_COLOR_NORM {
	float x, y, z;		// 頂点座標
	float r, g, b, a;	// 頂点の色(0.0〜1.0の乗算済みα)
	float vx, vy, vz;	// 法線ベクトル
};

// 頂点データ構造体(テクスチャ)
// { x, y, z, u, v, a }
struct VERTEX_TEXTURE {
	float x, y, z;		// 頂点座標
	float u, v;			// テクスチャー座標(0.0〜1.0の正規化座標)
	float a;			// 頂点のα値
};

// 頂点データ構造体(テクスチャ、法線)
// { x, y, z, u, v, a, vx, vy, vz }
struct VERTEX_TEXTURE_NORM {
	float x, y, z;		// 頂点座標
	float u, v;			// テクスチャー座標(0.0〜1.0の正規化座標)
	float a;			// 頂点のα値
	float vx, vy, vz;	// 法線ベクトル
};

// 頂点リストの種別
enum class VERTEX_TYPE : int {
	TRIANGLE_COLOR			= 1,	// 三角形のVERTEX_COLORのリスト (頂点数は3の倍数になる)
	TRIANGLE_COLOR_NORM		= 2,	// 三角形のVERTEX_COLOR_NORMのリスト (頂点数は3の倍数になる)
	TRIANGLE_TEXTURE		= 3,	// 三角形のVERTEX_TEXTUREのリスト (頂点数は3の倍数になる)
	TRIANGLE_TEXTURE_NORM	= 4,	// 三角形のVERTEX_TEXTURE_NORMのリスト (頂点数は3の倍数になる)
	QUAD_COLOR				= 5,	// 四角形のVERTEX_COLORのリスト (頂点数は4の倍数になる)
	QUAD_COLOR_NORM			= 6,	// 四角形のVERTEX_COLOR_NORMのリスト (頂点数は4の倍数になる)
	QUAD_TEXTURE			= 7,	// 四角形のVERTEX_TEXTUREのリスト (頂点数は4の倍数になる)
	QUAD_TEXTURE_NORM		= 8,	// 四角形のVERTEX_TEXTURE_NORMのリスト (頂点数は4の倍数になる)
};

// 合成モードの種別
enum class BLEND_MODE : int {
	NONE		= 0,	// 通常
	ADD			= 1,	// 加算
	SUB			= 2,	// 減算
	MUL			= 3,	// 乗算
	SCREEN		= 4,	// スクリーン
	OVERLAY		= 5,	// オーバーレイ
	LIGHT		= 6,	// 比較(明)
	DARK		= 7,	// 比較(暗)
	BRIGHTNESS	= 8,	// 輝度
	CHROMA		= 9,	// 色差
	SHADOW		= 10,	// 陰影
	LIGHT_DARK	= 11,	// 明暗
	DIFF		= 12,	// 差分
};

// ビルボードの種別
enum class BILLBOARD_MODE : int {
	NONE		= 0,	// 標準の向き(何もしない)
	SIDE		= 1,	// 横方向のみカメラに向ける
	DIRECTION	= 2,	// 縦横方向のみカメラに向ける
	CAMERA		= 3,	// カメラに向ける
};

// サンプラー(SampleState)の種別
enum class SAMPLER_MODE : int {
	CLIP	= 0,	// 領域外は透明色
	CLAMP	= 1,	// 領域外は一番外側の色
	LOOP	= 2,	// 領域外はループ
	MIRROR	= 3,	// 領域外は領域を反転しながらループ
	DOT		= 4,	// 拡大縮小補間をしない(領域外は透明色)
};

// 出力ブレンド(BlendState)の種別
enum class BLEND_STATE_MODE : int {
	COPY	= 0,	// 出力をそのままコピー
	MASK	= 1,	// α値のみを乗算 ※RGB値は利用されません
	DRAW	= 2,	// 出力をアルファブレンド
	ADD		= 3,	// 出力を加算合成
};

// カメラ制御状態の種別
enum class CAMERA_MODE : int {
	OFF			= 0,	// カメラ制御対象外
	ON			= 1,	// カメラ制御対象
	EDIT_VIEW	= 2,	// カメラ制御対象(編集用視点)
};

//----------------------------------------------------------------------------------

// 画像入力のピクセルフォーマット種別
enum class INPUT_PIXEL_FORMAT : int {
	RGBA	= 28,	// DXGI_FORMAT_R8G8B8A8_UNORM ※PIXEL_RGBA
	BGRA	= 87,	// DXGI_FORMAT_B8G8R8A8_UNORM
	BGR		= 88,	// DXGI_FORMAT_B8G8R8X8_UNORM
	PA64	= 11,	// DXGI_FORMAT_R16G16B16A16_UNORM
	HF64	= 10,	// DXGI_FORMAT_R16G16B16A16_FLOAT
	YUY2	= 107,	// DXGI_FORMAT_YUY2
	YC48	= 13,	// DXGI_FORMAT_R16G16B16A16_SNORM ※互換対応
};

// 画像出力のピクセルフォーマット種別
enum class OUTPUT_PIXEL_FORMAT : int {
	RGBA	= 28,	// DXGI_FORMAT_R8G8B8A8_UNORM ※PIXEL_RGBA
	PA64	= 11,	// DXGI_FORMAT_R16G16B16A16_UNORM
	HF64	= 10,	// DXGI_FORMAT_R16G16B16A16_FLOAT
};

//----------------------------------------------------------------------------------
 
// シーン情報構造体
struct SCENE_INFO {
	int width, height;		// シーンの解像度
	int rate, scale;		// シーンのフレームレート
	int sample_rate;		// シーンのサンプリングレート
	int id;					// シーンのID
	int origin_id;			// 描画処理の起点のシーンのID
	int flag;				// フラグ
	int64_t rendering_id;	// シーンの描画処理毎のID (画像・音声でID系統が異なります)
	static constexpr int FLAG_REFERENCE_FRAME = 1; // シーンチェンジ、モーションブラーの参照フレームの描画処理か？

	inline bool is_reference_frame() const { return flag & FLAG_REFERENCE_FRAME; }
};

// オブジェクト情報構造体
struct OBJECT_INFO {
	int64_t id;				// オブジェクトのID (アプリ起動毎の固有ID)
							// ※描画対象のオブジェクトの固有ID
	int frame;				// オブジェクトの現在のフレーム番号
	int frame_total;		// オブジェクトの総フレーム数
	double time;			// オブジェクトの現在の時間(秒)
	double time_total;		// オブジェクトの総時間(秒)
	int width, height;		// オブジェクトの現在の画像サイズ (画像フィルタのみ)
	int64_t sample_index;	// オブジェクトの現在の音声サンプル位置 (音声フィルタのみ)
	int64_t sample_total;	// オブジェクトの総サンプル数 (音声フィルタのみ)
	int sample_num;			// オブジェクトの現在の音声サンプル数 (音声フィルタのみ)
	int channel_num;		// オブジェクトの現在の音声チャンネル数 (音声フィルタのみ) ※通常2になります
	int64_t effect_id;		// オブジェクトの内の対象エフェクトのID (アプリ起動毎の固有ID)
							// ※処理対象のフィルタ効果、オブジェクト入出力の固有ID
	int flag;				// フラグ
	static constexpr int FLAG_FILTER_OBJECT = 1;	// フィルタオブジェクトか？
	static constexpr int FLAG_GROUP_TARGET = 2;		// グループ制御の対象か？
	static constexpr int FLAG_CAMERA_TARGET = 4;	// カメラ制御の対象か？ (画像フィルタのみ)
	int layer;				// オブジェクトの現在のレイヤー番号 ※描画対象のオブジェクトのレイヤー番号
	int	index;				// 複数オブジェクト時の現在の対象番号 ※個別オブジェクト用
	int	num;				// 複数オブジェクト時の対象数 (1 = 単体オブジェクト / 0 = 不定) ※個別オブジェクト用
	int frame_s;			// 全体(シーン)基準のオブジェクトの開始フレーム(0からの番号)
	int frame_e;			// 全体(シーン)基準のオブジェクトの終了フレーム(0からの番号)
	int effect_layer;		// 対象エフェクトの現在のレイヤー番号 ※自身のオブジェクトのレイヤー番号
	int origin_frame;		// 全体(シーン)基準のレンダリングの起点フレーム(0からの整数)
	OBJECT_HANDLE handle;	// 自身のオブジェクトのハンドル
	EFFECT_HANDLE effect_handle;	// 自身のエフェクトのハンドル

	inline bool is_filter_object() const { return flag & FLAG_FILTER_OBJECT; }
	inline bool is_group_target() const { return flag & FLAG_GROUP_TARGET; }
	inline bool is_camera_target() const { return flag & FLAG_CAMERA_TARGET; }
};

// オブジェクトの画像パラメータ構造体
struct OBJECT_IMAGE_PARAM {
	float x, y, z;		// 基準座標
	float rx, ry, rz;	// 回転角度 (360.0で1回転)
	float sx, sy, sz;	// 拡大率 (1.0=等倍)
	float cx, cy, cz;	// 中心座標 (基準座標からの相対)	
	float alpha;		// 不透明度 (0.0〜1.0/0.0=透明/1.0=不透明)
};

// オブジェクトの音声パラメータ構造体
struct OBJECT_AUDIO_PARAM {
	float vol_l, vol_r;	// 音量倍率 (1.0=等倍)
};

// エフェクト実行の設定パラメータ構造体
struct EFFECT_ITEM_PARAM {
	LPCWSTR name;	// 設定名 ※エイリアスファイルの設定のキーの名称
	LPCSTR value;	// 設定値(UTF8) ※エイリアスファイルの設定値と同じフォーマット
};

// カメラ制御のパラメータ構造体
struct CAMERA_PARAM {
	VECTOR_XYZ pos;		// カメラの座標
	VECTOR_XYZ target;	// カメラの目標座標
	VECTOR_XYZ focus;	// カメラの焦点座標 ※深度ぼけの焦点に利用
	VECTOR_XYZ up;		// カメラの上方向単位ベクトル
	float angle;		// カメラの傾き
	float distance;		// カメラからスクリーンまでの距離
	float bokeh;		// カメラの深度ぼけの強さ
};

//----------------------------------------------------------------------------------

// アンカー処理セクション構造体
// アンカーのドラッグ移動のコールバック関数内で利用出来ます
// コールバック関数内では汎用データ項目のvalueの参照先データを更新出来ます
struct ANCHOR_SECTION {
	// ANCHOR_HANDLEの関数で指定したアンカーのインデックス
	int index;

	// アンカーのドラッグ移動先の座標
	float x, y, z;

	// アンカーの今回のドラッグ移動量
	float dx, dy, dz;

	// アンカーのドラッグ開始座標
	float origin_x, origin_y, origin_z;

	// set_anchor_move_point_param()で渡されたパラメータデータ
	// ドラッグ開始時のパラメータデータが設定されます
	void* param;

	// ユーザーデータのポインタ (FLAG_USERDATAが有効の時に設定されます)
	// func_create()で返却したユーザーデータのポインタ
	void* userdata;

	// 編集セクション関数 ※アンカー処理中は参照系の関数が利用出来ます
	EDIT_SECTION* edit;

	// 自身のオブジェクトのハンドル
	OBJECT_HANDLE object;

	// 自身のエフェクトのハンドル
	EFFECT_HANDLE effect;

	// 指定のトラックバー項目の値を設定します
	// filter_item_track	: 対象のFILTER_ITEM_TRACKへのポインタ
	// index				: 設定値のインデックス (TRACK_INFO::paramに対応するインデックス)
	// value				: 設定する値
	void (*set_filter_item_track_value)(void* filter_item_track, int index, float value);

};

// アンカー操作ハンドル構造体
// アンカーの既定の座標系はオブジェクト座標系になります
struct ANCHOR_HANDLE {
	static constexpr int FLAG_SCREEN_POSITION	= 1;	// スクリーン座標系にする
	static constexpr int FLAG_SMALL_POINT		= 2;	// 小さいアンカーポイントにする ※移動アンカーポイント用
	static constexpr int FLAG_SNAP				= 4;	// アンカー移動時にスナップさせます ※set_anchor_target()で設定した座標にスナップします

	// 新しい関数に差し替えるので廃止します
	void (*deprecated_set_anchor_move_point)(int index, float x, float y, float z, int flag, void* param, void (*func_proc_anchor)(ANCHOR_SECTION* acnhor));

	// 新しい関数に差し替えるので廃止します
	void (*deprecated_set_anchor_line)(float x0, float y0, float z0, float x1, float y1, float z1, int flag, PIXEL_RGBA color);

	// ドラッグ移動可能なアンカーのポイントを設定する
	// index			: 任意のアンカーのインデックス ※ANCHOR_SECTIONに設定されます
	// x,y,z			: アンカーの座標 ※オブジェクトの座標系
	// flag				: アンカーのフラグ (ANCHOR_HANDLE::FLAG_XXX)
	// func_proc_anchor	: アンカーのドラッグ移動処理のコールバック関数
	void (*set_anchor_move_point)(int index, float x, float y, float z, int flag, void (*func_proc_anchor)(ANCHOR_SECTION* acnhor));

	// set_anchor_move_point()に任意のパラメータデータ(param,param_size)を渡せるようにした関数です
	// パラメータデータはアンカー制御側で確保された領域に複製されたものがANCHOR_SECTIONに設定されます
	// パラメータデータはドラッグ開始時のデータがANCHOR_SECTIONに設定されます
	// param		: 任意のパラメータデータへのポインタ
	// param_size	: 任意のパラメータデータのサイズ (0を指定した場合はparamのポインタがそのままANCHOR_SECTIONに設定されます)
	void (*set_anchor_move_point_param)(int index, float x, float y, float z, int flag, void* param, int param_size, void (*func_proc_anchor)(ANCHOR_SECTION* acnhor));

	// 既定色のアンカーのラインを設定する
	// x0,y0,z0		: アンカーの開始座標
	// x1,y1,z1		: アンカーの終了座標
	// flag			: アンカーのフラグ (ANCHOR_HANDLE::FLAG_XXX)
	void (*set_anchor_line)(float x0, float y0, float z0, float x1, float y1, float z1, int flag);

	// 指定色のアンカーのライン(破線)を設定する
	// x0,y0,z0		: アンカーの開始座標
	// x1,y1,z1		: アンカーの終了座標
	// flag			: アンカーのフラグ (ANCHOR_HANDLE::FLAG_XXX)
	// color		: アンカーの色
	void (*set_anchor_line_color)(float x0, float y0, float z0, float x1, float y1, float z1, int flag, PIXEL_RGBA color);

	// 既定色のアンカーの点を設定する
	// x,y,z		: アンカーの座標
	// flag			: アンカーのフラグ (ANCHOR_HANDLE::FLAG_XXX)
	void (*set_anchor_point)(float x, float y, float z, int flag);

	// 指定色のアンカーの点(中抜き)を設定する
	// x,y,z		: アンカーの座標
	// flag			: アンカーのフラグ (ANCHOR_HANDLE::FLAG_XXX)
	// color		: アンカーの色
	void (*set_anchor_point_color)(float x, float y, float z, int flag, PIXEL_RGBA color);

	// アンカーのスナップの対象先の座標を設定する
	// pos_list		: スナップの対象先の座標のリストへのポインタ
	// pos_num		: スナップの対象先の座標の数
	// flag			: アンカーのフラグ (ANCHOR_HANDLE::FLAG_XXX)
	void (*set_anchor_target)(VECTOR_XYZ* pos_list, int pos_num, int flag);

};

//----------------------------------------------------------------------------------

// 画像フィルタ処理用構造体
struct FILTER_PROC_VIDEO {
	// シーン情報
	const SCENE_INFO* scene;

	// オブジェクト情報
	const OBJECT_INFO* object;

	// 現在のオブジェクトの画像データをPIXEL_RGBA形式で取得する (VRAMからデータを取得します) 
	// buffer		: 画像データの格納先へのポインタ
	void (*get_image_data)(PIXEL_RGBA* buffer);

	// 現在のオブジェクトの画像データをPIXEL_RGBA形式で設定する (VRAMへデータを書き込みます) 
	// buffer		: 画像データへのポインタ (nullptrの場合は初期データ無しで画像サイズを変更します)
	// width,height	: 画像サイズ
	void (*set_image_data)(const PIXEL_RGBA* buffer, int width, int height);

	// 現在のオブジェクトのD3D画像リソースのポインタを取得する (ID3D11Texture2Dのポインタを取得します) 
	// 戻り値		: オブジェクト画像のID3D11Texture2Dのポインタ
	//				  ※現在の画像が変更(set_image_data)されるかフィルタ処理の終了まで有効
	ID3D11Texture2D* (*get_image_texture2d)();

	// 現在のフレームバッファのD3D画像リソースのポインタを取得する (ID3D11Texture2Dのポインタを取得します) 
	// 戻り値		: フレームバッファのID3D11Texture2Dのポインタ
	//				  ※フィルタ処理の終了まで有効
	ID3D11Texture2D* (*get_framebuffer_texture2d)();

	// 編集セクション関数
	// フィルタ処理中は参照系の関数が利用出来ます
	EDIT_SECTION* edit;

	// 現在のオブジェクトの画像パラメータ情報
	// パラメータを直接変更することが出来ます
	// ※このパラメータは画像出力項目のパラメータからの相対設定になります (スクリプトのobj.ox等と同じ)
	OBJECT_IMAGE_PARAM* param;

	// 指定オブジェクトの画像出力項目のパラメータを取得する
	// object		: 対象のオブジェクトのハンドル (nullptrを指定すると現在のオブジェクトが対象)
	//				  ※フィルタ処理対象のシーンにあるオブジェクトのみ取得出来ます
	// offset		: 取得時間のオフセット(秒) (0なら現時間)
	// output		: パラメータの格納先へのポインタ
	// output_size	: パラメータの格納先のサイズ ※サイズ分のみ取得されます
	// 戻り値		: 取得出来ない場合はfalse (画像オブジェクト以外が指定された場合)
	bool (*get_output_image_param)(OBJECT_HANDLE object, double offset, OBJECT_IMAGE_PARAM* param, int param_size);

	// 指定のレイヤーにある画像オブジェクトを取得します
	// layer	: 対象のレイヤー番号
	// offset	: 取得時間のオフセット(秒) (0なら現時間)
	// 戻り値	: 取得したオブジェクトのハンドル (存在しない場合はnullptrを返却)
	OBJECT_HANDLE (*get_image_object)(int layer, double offset);

	// 指定の画像リソースをフレームバッファに描画します
	// resource	: 画像リソース名
	//			  "object"			= 現在のオブジェクト ※nullptrの指定でも現在のオブジェクトになります
	//			  "resource:xxxx"	= 標準リソース(xxxxは任意の名前)
	//			  "tempbuffer"		= 仮想バッファ
	//			  "cache:xxxx"		= キャッシュバッファ(xxxxは任意の名前)
	//			  "image:xxxx"		= 画像ファイル(xxxxは画像ファイルパス) ※画像はVRAMにキャッシュされます
	// x,y,z	: 基準座標
	// rx,ry,rz	: 回転角度 (360.0で1回転)
	// sx,sy,sz	: 拡大率 (1.0=等倍)
	// alpha	: 不透明度 (0.0〜1.0/0.0=透明/1.0=不透明)
	// 戻り値	: 失敗した場合はfalse (画像リソース名が不正な場合等)
	bool (*draw_image)(LPCWSTR resource, float x, float y, float z, float rx, float ry, float rz, float sx, float sy, float sz, float alpha);

	// 指定の頂点リストのポリゴンをフレームバッファに描画します
	// vertex_type	: 頂点リストの種別
	// vertex_list	: 頂点データリストへのポインタ (指定した種別の頂点データバッファへのポインタ)
	// vertex_num	: 頂点リストの頂点数 (頂点データの数)
	// resource		: テクスチャ画像リソース名 ※テクスチャ付きの場合のみ利用 
	//				  "object"			= 現在のオブジェクト ※nullptrの指定でも現在のオブジェクトになります
	//				  "resource:xxxx"	= 標準リソース(xxxxは任意の名前)
	//				  "tempbuffer"		= 仮想バッファ
	//				  "cache:xxxx"		= キャッシュバッファ(xxxxは任意の名前)
	//				  "image:xxxx"		= 画像ファイル(xxxxは画像ファイルパス) ※画像はVRAMにキャッシュされます
	// 戻り値		: 失敗した場合はfalse (頂点数が不正な場合等)
	bool (*draw_poly)(VERTEX_TYPE vertex_type, const void* vertex_list, int vertex_num, LPCWSTR resource);

	// 標準のアンカー枠を設定します ※func_proc_video()でtrueを返却した場合は自動で設定されます
	// draw_image()などを利用してオブジェクトの描画を全て自身で処理する場合に利用します
	// width,height		: オブジェクトのサイズ ※0を指定すると固定サイズのアンカー枠になります
	void (*set_default_anchor)(int width, int height);

	// 描画時の合成モードを設定します
	// フレームバッファへの描画の合成モードは元々の合成モードが通常の場合のみ反映されます
	// 合成モードを利用すると描画処理が重くなります
	// blend	: 合成モード
	void (*set_blend_mode)(BLEND_MODE blend);

	// 描画時の光沢度を設定します
	// カメラ制御の光源設定が有効の時に利用されます
	// shine	: 光沢度(0.0〜1.0)
	void (*set_material_shine)(float shine);

	// 描画時のサンプラーを設定します
	// sampler	: サンプラー種別
	void (*set_sampler_mode)(SAMPLER_MODE sampler);

	// 描画時に裏面を非表示にするかを設定します
	// culling	: 裏面を非表示にするか？
	void (*set_culling_state)(bool culling);

	// 描画時にオブジェクトをカメラの方向に向けるかを設定します
	// billboard	: ビルボード種別
	void (*set_billboard_mode)(BILLBOARD_MODE billboard);

	// 画像リソースを作成する (VRAMへデータを書き込みます)
	// 画像リソースはdraw_image()などの描画に利用出来ます
	// ※既に存在する画像リソース名を指定した場合はリソースを更新します
	// resource		: 作成する画像リソース名
	//				  "object"			= 現在のオブジェクト ※nullptrの指定でも現在のオブジェクトになります
	//				  "resource:xxxx"	= 標準リソース(xxxxは任意の名前) ※フィルタ処理後に破棄されます
	//				  "tempbuffer"		= 仮想バッファ ※内部実装はキャッシュバッファと同じ
	//				  "cache:xxxx"		= キャッシュバッファ(xxxxは任意の名前) ※レンダリング処理共用のキャッシュバッファ
	// buffer		: 画像データへのポインタ ※PIXEL_RGBA形式 (nullptrの場合は初期データ無しで作成します)
	// width,height	: 画像サイズ
	void (*create_image_resource)(LPCWSTR resource, const PIXEL_RGBA* buffer, int width, int height);

	// 指定の画像リソースのD3D画像リソースのポインタを取得する (ID3D11Texture2Dのポインタを取得します) 
	// resource	: 画像リソース名
	//			  "object"			= 現在のオブジェクト ※nullptrの指定でも現在のオブジェクトになります
	//			  "resource:xxxx"	= 標準リソース(xxxxは任意の名前)
	//			  "tempbuffer"		= 仮想バッファ
	//			  "cache:xxxx"		= キャッシュバッファ(xxxxは任意の名前)
	//			  "image:xxxx"		= 画像ファイル(xxxxは画像ファイルパス) ※画像はVRAMにキャッシュされます
	//			  "random"			= 乱数バッファ(0.0〜1.0の乱数値の256x256の領域) ※DXGI_FORMAT_R32_FLOAT(r値のみ)になります
	// 戻り値	: 画像リソースのID3D11Texture2Dのポインタ (指定リソースが無い場合はnullptrを返却)
	//			  ※画像リソースが変更されるかフィルタ処理の終了まで有効
	ID3D11Texture2D* (*get_image_resource_texture2d)(LPCWSTR resource);

	// 画像リソースをコピーする
	// dst_resource	: コピー先の画像リソース名
	//				  ※既に存在する画像リソース名を指定した場合はリソースを更新します
	//				  "object"			= 現在のオブジェクト ※nullptrの指定でも現在のオブジェクトになります
	//				  "resource:xxxx"	= 標準リソース(xxxxは任意の名前) ※フィルタ処理後に破棄されます
	//				  "tempbuffer"		= 仮想バッファ ※内部実装はキャッシュバッファと同じ
	//				  "cache:xxxx"		= キャッシュバッファ(xxxxは任意の名前) ※レンダリング処理共用のキャッシュバッファ
	// src_resource	: コピー元の画像リソース名
	//				  "object"			= 現在のオブジェクト ※nullptrの指定でも現在のオブジェクトになります
	//				  "resource:xxxx"	= 標準リソース(xxxxは任意の名前)
	//				  "framebuffer"		= フレームバッファ
	//				  "tempbuffer"		= 仮想バッファ
	//				  "cache:xxxx"		= キャッシュバッファ(xxxxは任意の名前)
	//				  "image:xxxx"		= 画像ファイル(xxxxは画像ファイルパス) ※画像はVRAMにキャッシュされます
	//				  "random"			= 乱数バッファ(0.0〜1.0の乱数値の256x256の領域) ※DXGI_FORMAT_R32_FLOAT(r値のみ)になります
	//				  "layer:xxxx[+]"	= レイヤー上のオブジェクト(xxxxはレイヤー番号、末尾に"+"指定で追加フィルタを実行)
	//				  "before"			= 直前オブジェクト
	// 戻り値		: 失敗した場合はfalse (画像リソース名が不正な場合等)
	bool (*copy_image_resource)(LPCWSTR dst_resource, LPCWSTR src_resource);

	// 画像リソースをクリアする
	// resource		: クリアする画像リソース名
	//				  "object"			= 現在のオブジェクト ※nullptrの指定でも現在のオブジェクトになります
	//				  "resource:xxxx"	= 標準リソース(xxxxは任意の名前)
	//				  "tempbuffer"		= 仮想バッファ
	//				  "cache:xxxx"		= キャッシュバッファ(xxxxは任意の名前)
	// color		: クリアする色
	// 戻り値		: 失敗した場合はfalse (画像リソース名が不正な場合等)
	bool (*clear_image_resource)(LPCWSTR resource, PIXEL_RGBA color);

	// 指定の画像リソースを描画先の画像リソースに描画します
	// dst_resource	: 描画先の画像リソース名
	//				  "object"			= 現在のオブジェクト ※nullptrの指定でも現在のオブジェクトになります
	//				  "resource:xxxx"	= 標準リソース(xxxxは任意の名前)
	//				  "tempbuffer"		= 仮想バッファ
	//				  "cache:xxxx"		= キャッシュバッファ(xxxxは任意の名前)
	// src_resource	: 画像リソース名
	//				  "object"			= 現在のオブジェクト ※nullptrの指定でも現在のオブジェクトになります
	//				  "resource:xxxx"	= 標準リソース(xxxxは任意の名前)
	//				  "tempbuffer"		= 仮想バッファ
	//				  "cache:xxxx"		= キャッシュバッファ(xxxxは任意の名前)
	//				  "image:xxxx"		= 画像ファイル(xxxxは画像ファイルパス) ※画像はVRAMにキャッシュされます
	// x,y,z		: 基準座標
	// rx,ry,rz		: 回転角度 (360.0で1回転)
	// sx,sy,sz		: 拡大率 (1.0=等倍)
	// alpha		: 不透明度 (0.0〜1.0/0.0=透明/1.0=不透明)
	// 戻り値		: 失敗した場合はfalse (画像リソース名が不正な場合等)
	bool (*draw_image_to_resource)(LPCWSTR dst_resource, LPCWSTR src_resource, float x, float y, float z, float rx, float ry, float rz, float sx, float sy, float sz, float alpha);

	// 指定の頂点リストのポリゴンを描画先の画像リソースに描画します
	// dst_resource	: 描画先の画像リソース名
	//				  "object"			= 現在のオブジェクト ※nullptrの指定でも現在のオブジェクトになります
	//				  "resource:xxxx"	= 標準リソース(xxxxは任意の名前)
	//				  "tempbuffer"		= 仮想バッファ
	//				  "cache:xxxx"		= キャッシュバッファ(xxxxは任意の名前)
	// vertex_type	: 頂点リストの種別
	// vertex_list	: 頂点データリストへのポインタ (指定した種別の頂点データバッファへのポインタ)
	// vertex_num	: 頂点リストの頂点数 (頂点データの数)
	// src_resource	: テクスチャ画像リソース名 ※テクスチャ付きの場合のみ利用 
	//				  "object"			= 現在のオブジェクト ※nullptrの指定でも現在のオブジェクトになります
	//				  "resource:xxxx"	= 標準リソース(xxxxは任意の名前)
	//				  "tempbuffer"		= 仮想バッファ
	//				  "cache:xxxx"		= キャッシュバッファ(xxxxは任意の名前)
	//				  "image:xxxx"		= 画像ファイル(xxxxは画像ファイルパス) ※画像はVRAMにキャッシュされます
	// 戻り値		: 失敗した場合はfalse (頂点数が不正な場合等)
	bool (*draw_poly_to_resource)(LPCWSTR dst_resource, VERTEX_TYPE vertex_type, const void* vertex_list, int vertex_num, LPCWSTR src_resource);

	// ピクセルシェーダーを実行します
	// cso_file			: コンパイル済みピクセルシェーダーのバイナリファイル名 ※ファイル名部分のみ
	//					  プラグインと同じフォルダのファイルから読み込んでキャッシュします
	//					  ※ピクセルシェーダー5.0でコンパイルしたものが利用出来ます
	//					  ピクセルシェーダーの入力は下記が利用できます
	//						float4 psmain(float4 pos : SV_Position) : SV_Target
	//						float4 psmain(float4 pos : SV_Position, float2 uv : TEXCOORD) : SV_Target
	//					  ※シェーダーリフレクションを利用してシグネチャから判別しています
	// target			: 出力先の画像リソース名
	//					  Direct3Dのレンダーターゲットに設定されます
	//					  "object"			= 現在のオブジェクト ※nullptrの指定でも現在のオブジェクトになります
	//					  "resource:xxxx"	= 標準リソース(xxxxは任意の名前)
	//					  "framebuffer"		= フレームバッファ
	//					  "tempbuffer"		= 仮想バッファ
	//					  "cache:xxxx"		= キャッシュバッファ(xxxxは任意の名前)
	// resource_list	: 参照する画像リソース名のリストへのポインタ ※nullptrの場合は設定無し
	//					  Direct3Dのシェーダーリソース(t0〜)に設定されます ※レンダーターゲットと同じリソースは利用出来ません
	//					  "object"			= 現在のオブジェクト ※nullptrの指定でも現在のオブジェクトになります
	//					  "resource:xxxx"	= 標準リソース(xxxxは任意の名前)
	//					  "tempbuffer"		= 仮想バッファ
	//					  "cache:xxxx"		= キャッシュバッファ(xxxxは任意の名前)
	//					  "image:xxxx"		= 画像ファイル(xxxxは画像ファイルパス) ※画像はVRAMにキャッシュされます
	//					  "random"			= 乱数バッファ(0.0〜1.0の乱数値の256x256の領域) ※DXGI_FORMAT_R32_FLOAT(r値のみ)になります
	// resource_num		: 参照する画像リソースの数
	// constant			: 定数バッファへのポインタ ※nullptrの場合は定数バッファの設定無し
	//					  Direct3Dの定数バッファ(b0)に設定します
	// constant_size	: 定数バッファのサイズ
	// blend_state		: Direct3DのBlendStateを設定します ※nullptrの場合は出力をそのままコピー
	// sampler_state	: Direct3DのSamplerState(s0)を設定します ※nullptrの場合は設定無し
	// 戻り値			: 失敗した場合はfalse (画像リソース名が不正な場合等)
	bool (*exec_pixelshader_file)(LPCWSTR cso_file, LPCWSTR target, LPCWSTR* resource_list, int resource_num, void* constant, int constant_size, ID3D11BlendState* blend_state, ID3D11SamplerState* sampler_state);

	// コンピュートシェーダーを実行します
	// cso_file			: コンパイル済みコンピュートシェーダーのバイナリファイル名 ※ファイル名部分のみ
	//					  プラグインと同じフォルダのファイルから読み込んでキャッシュします
	//					  ※コンピュートシェーダー5.0でコンパイルしたものが利用出来ます
	// target_list		: 読み書き先の画像リソース名のリストへのポインタ
	//					  Direct3DのUnorderedAccessリソース(u0〜)に設定されます
	//					  "object"			= 現在のオブジェクト ※nullptrの指定でも現在のオブジェクトになります
	//					  "resource:xxxx"	= 標準リソース(xxxxは任意の名前)
	//					  "framebuffer"		= フレームバッファ
	//					  "tempbuffer"		= 仮想バッファ
	//					  "cache:xxxx"		= キャッシュバッファ(xxxxは任意の名前)
	// target_num		: 読み書き先の画像リソースの数
	// resource_list	: 参照する画像リソース名のリストへのポインタ ※nullptrの場合は設定無し
	//					  Direct3Dのシェーダーリソース(t0〜)に設定されます ※UnorderedAccessリソースと同じリソースは利用出来ません
	//					  "object"			= 現在のオブジェクト ※nullptrの指定でも現在のオブジェクトになります
	//					  "resource:xxxx"	= 標準リソース(xxxxは任意の名前)
	//					  "tempbuffer"		= 仮想バッファ
	//					  "cache:xxxx"		= キャッシュバッファ(xxxxは任意の名前)
	//					  "image:xxxx"		= 画像ファイル(xxxxは画像ファイルパス) ※画像はVRAMにキャッシュされます
	//					  "random"			= 乱数バッファ(0.0〜1.0の乱数値の256x256の領域) ※DXGI_FORMAT_R32_FLOAT(r値のみ)になります
	// resource_num		: 参照する画像リソースの数
	// constant			: 定数バッファへのポインタ ※nullptrの場合は定数バッファの設定無し
	//					  Direct3Dの定数バッファ(b0)に設定します
	// constant_size	: 定数バッファのサイズ
	// count_x			: X軸スレッドグループ数
	// count_y			: Y軸スレッドグループ数
	// count_z			: Z軸スレッドグループ数
	// sampler_state	: Direct3DのSamplerState(s0)を設定します ※nullptrの場合は設定無し
	// 戻り値			: 失敗した場合はfalse (画像リソース名が不正な場合等)
	bool (*exec_computeshader_file)(LPCWSTR cso_file, LPCWSTR* target_list, int target_num, LPCWSTR* resource_list, int resource_num, void* constant, int constant_size, int count_x, int count_y, int count_z, ID3D11SamplerState* sampler_state);

	// 定義済みのD3Dの出力ブレンドのリソースのポインタを取得する (ID3D11BlendStateのポインタを取得します) 
	// blend	: 出力ブレンド種別
	// 戻り値	: ID3D11BlendStateのポインタ (指定種別が無い場合はnullptrを返却)
	ID3D11BlendState* (*get_blend_state)(BLEND_STATE_MODE blend);

	// 定義済みのD3Dのサンプラーのリソースのポインタを取得する (ID3D11SamplerStateのポインタを取得します) 
	// sampler	: サンプラー種別
	// 戻り値	: ID3D11SamplerStateのポインタ (指定種別が無い場合はnullptrを返却)
	ID3D11SamplerState* (*get_sampler_state)(SAMPLER_MODE sampler);

	// ピクセルシェーダーを実行します
	// data				: コンパイル済みピクセルシェーダーのデータへのポインタ(ヘッダーファイルとして出力したデータを利用する)
	// data_size		: コンパイル済みピクセルシェーダーのサイズ
	//					  ※ピクセルシェーダー5.0でコンパイルしたものが利用出来ます
	//					  ピクセルシェーダーの入力は下記が利用できます
	//						float4 psmain(float4 pos : SV_Position) : SV_Target
	//						float4 psmain(float4 pos : SV_Position, float2 uv : TEXCOORD) : SV_Target
	//					  ※シェーダーリフレクションを利用してシグネチャから判別しています
	// target			: 出力先の画像リソース名
	//					  Direct3Dのレンダーターゲットに設定されます
	//					  "object"			= 現在のオブジェクト ※nullptrの指定でも現在のオブジェクトになります
	//					  "resource:xxxx"	= 標準リソース(xxxxは任意の名前)
	//					  "framebuffer"		= フレームバッファ
	//					  "tempbuffer"		= 仮想バッファ
	//					  "cache:xxxx"		= キャッシュバッファ(xxxxは任意の名前)
	// resource_list	: 参照する画像リソース名のリストへのポインタ ※nullptrの場合は設定無し
	//					  Direct3Dのシェーダーリソース(t0〜)に設定されます ※レンダーターゲットと同じリソースは利用出来ません
	//					  "object"			= 現在のオブジェクト ※nullptrの指定でも現在のオブジェクトになります
	//					  "resource:xxxx"	= 標準リソース(xxxxは任意の名前)
	//					  "tempbuffer"		= 仮想バッファ
	//					  "cache:xxxx"		= キャッシュバッファ(xxxxは任意の名前)
	//					  "image:xxxx"		= 画像ファイル(xxxxは画像ファイルパス) ※画像はVRAMにキャッシュされます
	//					  "random"			= 乱数バッファ(0.0〜1.0の乱数値の256x256の領域) ※DXGI_FORMAT_R32_FLOAT(r値のみ)になります
	// resource_num		: 参照する画像リソースの数
	// constant			: 定数バッファへのポインタ ※nullptrの場合は定数バッファの設定無し
	//					  Direct3Dの定数バッファ(b0)に設定します
	// constant_size	: 定数バッファのサイズ
	// blend_state		: Direct3DのBlendStateを設定します ※nullptrの場合は出力をそのままコピー
	// sampler_state	: Direct3DのSamplerState(s0)を設定します ※nullptrの場合は設定無し
	// 戻り値			: 失敗した場合はfalse (画像リソース名が不正な場合等)
	bool (*exec_pixelshader_data)(const BYTE* data, int data_size, LPCWSTR target, LPCWSTR* resource_list, int resource_num, void* constant, int constant_size, ID3D11BlendState* blend_state, ID3D11SamplerState* sampler_state);

	// コンピュートシェーダーを実行します
	// data				: コンパイル済みコンピュートシェーダーのデータへのポインタ(ヘッダーファイルとして出力したデータを利用する)
	// data_size		: コンパイル済みコンピュートシェーダーのサイズ
	//					  ※コンピュートシェーダー5.0でコンパイルしたものが利用出来ます
	// target_list		: 読み書き先の画像リソース名のリストへのポインタ
	//					  Direct3DのUnorderedAccessリソース(u0〜)に設定されます
	//					  "object"			= 現在のオブジェクト ※nullptrの指定でも現在のオブジェクトになります
	//					  "resource:xxxx"	= 標準リソース(xxxxは任意の名前)
	//					  "framebuffer"		= フレームバッファ
	//					  "tempbuffer"		= 仮想バッファ
	//					  "cache:xxxx"		= キャッシュバッファ(xxxxは任意の名前)
	// target_num		: 読み書き先の画像リソースの数
	// resource_list	: 参照する画像リソース名のリストへのポインタ ※nullptrの場合は設定無し
	//					  Direct3Dのシェーダーリソース(t0〜)に設定されます ※UnorderedAccessリソースと同じリソースは利用出来ません
	//					  "object"			= 現在のオブジェクト ※nullptrの指定でも現在のオブジェクトになります
	//					  "resource:xxxx"	= 標準リソース(xxxxは任意の名前)
	//					  "tempbuffer"		= 仮想バッファ
	//					  "cache:xxxx"		= キャッシュバッファ(xxxxは任意の名前)
	//					  "image:xxxx"		= 画像ファイル(xxxxは画像ファイルパス) ※画像はVRAMにキャッシュされます
	//					  "random"			= 乱数バッファ(0.0〜1.0の乱数値の256x256の領域) ※DXGI_FORMAT_R32_FLOAT(r値のみ)になります
	// resource_num		: 参照する画像リソースの数
	// constant			: 定数バッファへのポインタ ※nullptrの場合は定数バッファの設定無し
	//					  Direct3Dの定数バッファ(b0)に設定します
	// constant_size	: 定数バッファのサイズ
	// count_x			: X軸スレッドグループ数
	// count_y			: Y軸スレッドグループ数
	// count_z			: Z軸スレッドグループ数
	// sampler_state	: Direct3DのSamplerState(s0)を設定します ※nullptrの場合は設定無し
	// 戻り値			: 失敗した場合はfalse (画像リソース名が不正な場合等)
	bool (*exec_computeshader_data)(const BYTE* data, int data_size, LPCWSTR* target_list, int target_num, LPCWSTR* resource_list, int resource_num, void* constant, int constant_size, int count_x, int count_y, int count_z, ID3D11SamplerState* sampler_state);

	// 指定の画像リソースのサイズを取得する
	// resource		: 画像リソース名
	//				  "object"			= 現在のオブジェクト ※nullptrの指定でも現在のオブジェクトになります
	//				  "resource:xxxx"	= 標準リソース(xxxxは任意の名前)
	//				  "tempbuffer"		= 仮想バッファ
	//				  "cache:xxxx"		= キャッシュバッファ(xxxxは任意の名前)
	//				  "image:xxxx"		= 画像ファイル(xxxxは画像ファイルパス) ※画像はVRAMにキャッシュされます
	// width,height	: 画像サイズの格納先へのポインタ
	// 戻り値		: 失敗した場合はfalse (画像リソース名が不正な場合等)
	bool (*get_image_resource_size)(LPCWSTR resource, int* width, int* height);

	// 画像リソースから指定フォーマットの画像データを取得する (VRAMからデータを取得します) 
	// resource		: 画像リソース名
	//				  "object"			= 現在のオブジェクト ※nullptrの指定でも現在のオブジェクトになります
	//				  "resource:xxxx"	= 標準リソース(xxxxは任意の名前)
	// buffer		: 画像データの格納先へのポインタ
	// width,height	: 画像データの格納先のサイズ ※画像リソースとサイズが一致する場合のみ取得出来ます
	// pitch		: 画像データの格納先の横1ラインのバイト数
	// format		: 取得する画像データのピクセルフォーマット
	// 戻り値		: 失敗した場合はfalse (画像リソース名が不正な場合等)
	bool (*get_image_resource_data)(LPCWSTR resource, void* buffer, int width, int height, int pitch, OUTPUT_PIXEL_FORMAT format);

	// 画像リソースに指定フォーマットの画像データを設定する (VRAMへデータを書き込みます)
	// ※存在しない画像リソース名を指定した場合は新規作成します
	// resource		: 作成する画像リソース名
	//				  "object"			= 現在のオブジェクト ※nullptrの指定でも現在のオブジェクトになります
	//				  "resource:xxxx"	= 標準リソース(xxxxは任意の名前) ※フィルタ処理後に破棄されます
	// buffer		: 画像データへのポインタ
	// width,height	: 画像サイズ
	// pitch		: 画像データの横1ラインのバイト数
	// format		: 画像データのピクセルフォーマット
	// 戻り値		: 失敗した場合はfalse (画像リソース名が不正な場合等)
	bool (*set_image_resource_data)(LPCWSTR resource, const void* buffer, int width, int height, int pitch, INPUT_PIXEL_FORMAT format);

	// 冗長なので廃止します ※EDIT_SECTIONに移動しました
	IDWriteFont* (*deprecated_get_font)(LPCWSTR font);

	// 指定の汎用データ項目のデータサイズを変更します
	// サイズを変更すると汎用データのポインタは更新されます
	// filter_item_data	: 対象のFILTER_ITEM_DATAへのポインタ
	// size				: 汎用データのサイズ
	void (*set_filter_item_data_size)(void* filter_item_data, int size);

	// ユーザーデータのポインタ (FLAG_USERDATAが有効の時に設定されます)
	// func_create()で返却したユーザーデータのポインタ
	void* userdata;

	// 画像リソースを解放します
	// resource		: 解放する画像リソース名
	//				  "resource:xxxx"	= 標準リソース(xxxxは任意の名前)
	// 戻り値		: 失敗した場合はfalse (画像リソース名が不正な場合等)
	bool (*release_image_resource)(LPCWSTR resource);

	// 指定のエフェクトを実行します
	// フィルタ効果、入力項目(図形等)のエフェクトが実行出来ます
	// ※name,param_list,resourceの全てをnullptr指定すると自身以降のフィルタ効果を実行します
	// name			: 実行するエフェクト名 (エイリアスファイルのeffect.nameの値)
	// param_list	: 設定パラメータのリストへのポインタ ※nullptrの場合は設定無し
	// param_num	: 設定パラメータの数
	// resource		: エフェクトの処理対象の画像リソース名 ※エフェクトが入力項目の場合は新規作成します
	//				  "object"			= 現在のオブジェクト ※nullptrの指定でも現在のオブジェクトになります
	//				  "resource:xxxx"	= 標準リソース(xxxxは任意の名前)
	//				  ※標準リソースが対象の場合も現在のオブジェクトの画像パラメータが参照・更新されます
	// 戻り値		: 失敗した場合はfalse (エフェクト名や画像リソース名が不正な場合等)
	bool (*exec_effect)(LPCWSTR name, EFFECT_ITEM_PARAM* param_list, int param_num, LPCWSTR resource);

	// 描画時の合成モードを設定します
	// set_blend_mode()と異なりフレームバッファへの描画の合成モードも常に反映されます
	// 合成モードを利用すると描画処理が重くなります
	// blend	: 合成モード
	void (*set_blend_mode_force)(BLEND_MODE blend);

	// 現在のオブジェクトに影響しているグループ制御オブジェクトを取得します
	// layer	: 上位の影響しているグループ制御のインデックス(0は直前のグループ制御) 
	// 戻り値	: 取得したグループ制御オブジェクトのハンドル (グループ制御対象外の場合はnullptrを返却)
	OBJECT_HANDLE (*get_group_control_object)(int index);

	// 現在のオブジェクトに適用されるグループ制御の座標変換行列を取得します (グループ制御対象を結合した行列)
	// 戻り値	: グループ制御対象外の場合はfalse
	bool (*get_group_matrix)(DirectX::XMMATRIX* matrix);

	// 現在のオブジェクトのカメラ制御の状態を取得します
	// 戻り値	: カメラ制御状態
	CAMERA_MODE (*get_camera_mode)();

	// 現在のオブジェクトに影響しているカメラ制御オブジェクトを取得します
	// 戻り値	: 取得したカメラ制御オブジェクトのハンドル (カメラ制御対象外の場合はnullptrを返却)
	OBJECT_HANDLE (*get_camera_control_object)();

	// アンカー操作ハンドル
	// アンカーが設定出来ない場合はnullptrが設定されます
	ANCHOR_HANDLE* anchor;

	// 現在のオブジェクトを個別オブジェクトとして描画します
	// 個別オブジェクトの数だけインデックスを増やしながら呼び出す必要があります
	// 関数の実行後は現在のオブジェクトの画像が破棄されます
	// index	: 描画する個別オブジェクトのインデックス
	// num		: 描画する個別オブジェクトの数
	// offset	: 描画する個別オブジェクトの基準時間のオフセット(秒)
	void (*exec_multi_object)(int index, int num, double offset);

	// 現在のオブジェクトに適用されるカメラ制御のパラメータを取得します
	// param		: パラメータの格納先へのポインタ
	// param_size	: パラメータの格納先のサイズ ※サイズ分のみ取得されます
	// 戻り値		: カメラ制御対象外の場合はfalse
	bool (*get_camera_param)(CAMERA_PARAM* param, int param_size);

};

//----------------------------------------------------------------------------------

// 音声フィルタ処理用構造体
struct FILTER_PROC_AUDIO {
	// シーン情報
	const SCENE_INFO* scene;

	// オブジェクト情報
	const OBJECT_INFO* object;

	// 現在のオブジェクトの音声データを取得する
	// buffer		: 音声データの格納先へのポインタ ※音声データはPCM(float)32bit
	// channel		: 音声データのチャンネル ( 0 = 左チャンネル / 1 = 右チャンネル )
	void (*get_sample_data)(float* buffer, int channel);

	// 現在のオブジェクトの音声データを設定する
	// buffer		: 音声データへのポインタ ※音声データはPCM(float)32bit
	// channel		: 音声データのチャンネル ( 0 = 左チャンネル / 1 = 右チャンネル )
	void (*set_sample_data)(const float* buffer, int channel);

	// 編集セクション関数
	// フィルタ処理中は参照系の関数が利用出来ます
	EDIT_SECTION* edit;

	// 現在のオブジェクトの音声パラメータ情報
	// パラメータを直接変更することが出来ます
	// ※このパラメータは音声出力項目のパラメータからの相対設定になります
	OBJECT_AUDIO_PARAM* param;

	// 指定オブジェクトの音声出力項目のパラメータを取得する
	// object		: 対象のオブジェクトのハンドル (nullptrを指定すると現在のオブジェクトが対象)
	//				  ※フィルタ処理対象のシーンにあるオブジェクトのみ取得出来ます
	// offset		: 取得時間のオフセット(秒) (0なら現時間)
	// param		: パラメータの格納先へのポインタ
	// param_size	: パラメータの格納先のサイズ ※サイズ分のみ取得されます
	// 戻り値		: 取得出来ない場合はfalse (音声オブジェクト以外が指定された場合)
	bool (*get_output_audio_param)(OBJECT_HANDLE object, double offset, OBJECT_AUDIO_PARAM* param, int param_size);

	// 指定のレイヤー位置にある音声オブジェクトを取得します
	// layer	: 対象のレイヤー番号
	// offset	: 取得時間のオフセット(秒) (0なら現時間)
	// 戻り値	: 取得したオブジェクトのハンドル (存在しない場合はnullptrを返却)
	OBJECT_HANDLE (*get_audio_object)(int layer, double offset);

	// 指定の汎用データ項目のデータサイズを変更します
	// サイズを変更すると汎用データのポインタは更新されます
	// filter_item_data	: 対象のFILTER_ITEM_DATAへのポインタ
	// size				: 汎用データのサイズ (16KB以下)
	void (*set_filter_item_data_size)(void* filter_item_data, int size);

	// ユーザーデータのポインタ (FLAG_USERDATAが有効の時に設定されます)
	// func_create()で返却したユーザーデータのポインタ
	void* userdata;

	// 現在のオーディオバッファのデータを取得する
	// buffer		: 音声データの格納先へのポインタ ※音声データはPCM(float)32bit
	// channel		: 音声データのチャンネル ( 0 = 左チャンネル / 1 = 右チャンネル )
	void (*get_audiobuffer_data)(float* buffer, int channel);

	// 現在のオーディオバッファのデータを設定する
	// buffer		: 音声データへのポインタ ※音声データはPCM(float)32bit
	// channel		: 音声データのチャンネル ( 0 = 左チャンネル / 1 = 右チャンネル )
	void (*set_audiobuffer_data)(const float* buffer, int channel);

};

//----------------------------------------------------------------------------------

// フィルタプラグイン構造体
struct FILTER_PLUGIN_TABLE {
	int flag;									// フラグ
	static constexpr int FLAG_VIDEO = 1;		// 画像フィルタをサポートする
	static constexpr int FLAG_AUDIO = 2;		// 音声フィルタをサポートする
												// 画像と音声のフィルタ処理は別々のスレッドで処理されます
	static constexpr int FLAG_INPUT = 4;		// メディアオブジェクトの初期入力をする (メディアオブジェクトにする場合)
	static constexpr int FLAG_FILTER = 8;		// フィルタオブジェクトをサポートする (フィルタオブジェクトに対応する場合)
												// フィルタオブジェクトの場合は画像サイズの変更が出来ません
	static constexpr int FLAG_USERDATA = 16;	// ユーザーデータをサポートする ※func_create(),func_destroy()が呼ばれるようになります
	static constexpr int FLAG_HIDEMENU = 32;	// オブジェクト・フィルタ効果の追加メニューリストに表示しない
	LPCWSTR name;				// プラグインの名前
	LPCWSTR label;				// ラベルの初期値 (nullptrならデフォルトのラベルになります)
	LPCWSTR information;		// プラグインの情報
	void** items;				// 設定項目の定義 (FILTER_ITEM_XXXポインタを列挙してnull終端したリストへのポインタ)

	// 画像フィルタ処理関数へのポインタ (FLAG_VIDEOが有効の時のみ呼ばれます)
	// 戻り値	: falseを返却すると以降のフィルタや出力処理が中断されます
	bool (*func_proc_video)(FILTER_PROC_VIDEO* video);

	// 音声フィルタ処理関数へのポインタ (FLAG_AUDIOが有効の時のみ呼ばれます)
	// 戻り値	: falseを返却すると以降のフィルタや出力処理が中断されます
	bool (*func_proc_audio)(FILTER_PROC_AUDIO* audio);

	// エフェクトのインスタンスが生成される時に呼ばれる関数へのポインタ (FLAG_USERDATAが有効の時のみ呼ばれます)
	// ※オブジェクトと関連しない状態でも呼ばれます
	// effect_id	: エフェクトのID (アプリ起動毎の固有ID)
	// 戻り値		: 任意のユーザーデータのポインタ
	void* (*func_create)(int64_t effect_id);

	// エフェクトのインスタンスが破棄される時に呼ばれる関数へのポインタ (FLAG_USERDATAが有効の時のみ呼ばれます)
	// 編集データやUndoバッファ等の全てのインスタンスが破棄されると呼ばれます
	// ※オブジェクトと関連しない状態でも呼ばれます
	// effect_id	: エフェクトのID (アプリ起動毎の固有ID)
	// userdata		: func_create()で返却したユーザーデータのポインタ
	void (*func_destroy)(int64_t effect_id, void* userdata);

};

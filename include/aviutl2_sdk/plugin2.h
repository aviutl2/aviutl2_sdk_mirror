#pragma once
//----------------------------------------------------------------------------------
//	汎用プラグイン ヘッダーファイル for AviUtl ExEdit2
//	By ＫＥＮくん
//----------------------------------------------------------------------------------

//	汎用プラグインは下記の関数を外部公開すると呼び出されます
//
//	汎用プラグイン構造体のポインタを渡す関数 (任意)
//		COMMON_PLUGIN_TABLE* GetCommonPluginTable(void)
//
//	プラグイン登録関数 (必須)
//		void RegisterPlugin(HOST_APP_TABLE* host)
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

struct INPUT_PLUGIN_TABLE;
struct OUTPUT_PLUGIN_TABLE;
struct FILTER_PLUGIN_TABLE;
struct SCRIPT_MODULE_TABLE;
struct EDIT_HANDLE;
struct PROJECT_FILE;
struct PIXEL_RGBA;
struct IDWriteFontCollection;
struct IDWriteFont;
struct ID3D11Device3;

// 汎用プラグイン構造体
struct COMMON_PLUGIN_TABLE {
	LPCWSTR name;				// プラグインの名前
	LPCWSTR information;		// プラグインの情報
};

//----------------------------------------------------------------------------------

// オブジェクトハンドル
typedef void* OBJECT_HANDLE;
// エフェクトハンドル
typedef void* EFFECT_HANDLE;

// レイヤー・フレーム情報構造体
// フレーム番号、レイヤー番号が0からの番号になります ※UI表示と異なります
struct OBJECT_LAYER_FRAME {
	int layer;	// レイヤー番号
	int start;	// 開始フレーム番号
	int end;	// 終了フレーム番号
};

// メディア情報構造体
struct MEDIA_INFO {
	int video_track_num;	// Videoトラック数 ※0ならVideo無し
	int audio_track_num;	// Audioトラック数 ※0ならAudio無し
	double total_time;		// 総時間 ※静止画の場合は0
	int width, height;		// 解像度
};

// モジュール情報構造体
struct MODULE_INFO {
	int type;
	static constexpr int TYPE_SCRIPT_FILTER	= 1;	// フィルタスクリプト
	static constexpr int TYPE_SCRIPT_OBJECT	= 2;	// オブジェクトスクリプト
	static constexpr int TYPE_SCRIPT_CAMERA	= 3;	// カメラスクリプト
	static constexpr int TYPE_SCRIPT_TRACK	= 4;	// トラックバースクリプト
	static constexpr int TYPE_SCRIPT_MODULE	= 5;	// スクリプトモジュール
	static constexpr int TYPE_PLUGIN_INPUT	= 6;	// 入力プラグイン
	static constexpr int TYPE_PLUGIN_OUTPUT	= 7;	// 出力プラグイン
	static constexpr int TYPE_PLUGIN_FILTER	= 8;	// フィルタプラグイン
	static constexpr int TYPE_PLUGIN_COMMON	= 9;	// 汎用プラグイン
	LPCWSTR name;
	LPCWSTR information;
};

// トラックバー情報構造体
struct TRACK_INFO {
	LPCWSTR mode;		// トラックバーの移動モードの名称 ※移動無しの場合はnullptr
	double* param;		// トラックバーの設定値の配列へのポインタ ※設定値が無い場合はnullptr
	int param_num;		// トラックバーの設定値の数
	bool accelerate;	// トラックバーの加速度が有効か？
	bool decelerate;	// トラックバーの減速度が有効か？
	bool twopoint;		// トラックバーの中間点無視が有効か？
	bool timecontrol;	// トラックバーの時間制御が有効か？
	int group_num;		// 所属グループのトラックバーの数 ※グループ化されていない場合は1
	int group_index;	// 所属グループ内のインデックス
	LPCWSTR group_name;	// 所属グループの名称 ※グループ化されていない場合はnullptr
};

// パレット情報構造体
struct PALETTE_INFO {
	static constexpr int PALETTE_NUM = 64;
	struct {
		unsigned char r, g, b, a;	// パレット色 ※aは常に255
	} color[PALETTE_NUM];
};

// BPM情報構造体
struct BPM_INFO {
	float tempo;	// テンポ
	int	beat;		// 拍子
	double start;	// 開始位置(秒)
	float offset;	// 拍子オフセット(秒)
};

// イベント種別
enum class EVENT_TYPE : int {
	UPDATE_OBJECT = 1,			// オブジェクト情報の更新
	CHANGE_EDIT_FRAME = 2,		// 現在の編集フレームの移動
	CHANGE_EDIT_SCENE = 3,		// 現在の編集シーンの変更 ※シーン情報の更新も含まれる
	CHANGE_FOCUS_OBJECT = 4,	// 選択されているオブジェクトの変更
	CHANGE_EDIT_STATE = 5,		// 編集状態の変更(プレビュー再生・ファイル出力の開始終了時)
	RELOAD_LANGUAGE = 6,		// 言語設定の再読み込み
};

// オブジェクトフラグ種別
enum class OBJECT_FLAG_TYPE : int {
	ENABLE_GROUP = 1,			// グループ制御対象の有効・無効
	ENABLE_CAMERA = 2,			// カメラ制御対象の有効・無効
	CLIPPING_OBJECT = 3,		// クリッピングオブジェクトの有効・無効
	CLIPPING_UPPER_OBJECT = 4,	// 上のオブジェクトでクリッピングの有効・無効
};

//----------------------------------------------------------------------------------

// 編集情報構造体
// フレーム番号、レイヤー番号が0からの番号になります ※UI表示と異なります
struct EDIT_INFO {
	int width, height;			// シーンの解像度
	int rate, scale;			// シーンのフレームレート
	int sample_rate;			// シーンのサンプリングレート
	int frame;					// 現在のカーソルのフレーム番号
	int layer;					// 現在の選択レイヤー番号
	int frame_max;				// オブジェクトが存在する最大のフレーム番号
	int layer_max;				// オブジェクトが存在する最大のレイヤー番号
	int display_frame_start;	// レイヤー編集で表示されているフレームの開始番号
	int display_layer_start;	// レイヤー編集で表示されているレイヤーの開始番号
	int display_frame_num;		// レイヤー編集で表示されているフレーム数 ※厳密ではないです
	int display_layer_num;		// レイヤー編集で表示されているレイヤー数 ※厳密ではないです
	int select_range_start;		// フレーム範囲選択の開始フレーム番号 ※未選択の場合は-1
	int select_range_end;		// フレーム範囲選択の終了フレーム番号 ※未選択の場合は-1
	float grid_bpm_tempo;		// グリッド(BPM)のテンポ ※先頭のBPM情報
	int grid_bpm_beat;			// グリッド(BPM)の拍子 ※先頭のBPM情報
	float grid_bpm_offset;		// グリッド(BPM)の拍子オフセット ※先頭のBPM情報
	int scene_id;				// シーンのID
	struct COLOR {
		unsigned char r, g, b, a;
	};
	COLOR background;			// シーンの背景色
};

// 編集セクション構造体
// メニュー選択やプロジェクト編集のコールバック関数内で利用出来ます
// フレーム番号、レイヤー番号が0からの番号になります ※UI表示と異なります
struct EDIT_SECTION {
	// 編集情報 (call_read_section利用不可)
	EDIT_INFO* info;

	// 指定の位置にオブジェクトエイリアスを作成します (call_read_section利用不可)
	// alias	: オブジェクトエイリアスデータ(UTF-8)へのポインタ
	//			  オブジェクトエイリアスファイル(.object)と同じフォーマットになります
	// layer	: 作成するレイヤー番号
	// frame	: 作成するフレーム番号
	// length	: オブジェクトのフレーム数 ※エイリアスデータにフレーム情報がある場合はフレーム情報から長さが設定されます
	//			  フレーム数に0を指定した場合は長さや追加位置が自動調整されます
	// 戻り値	: 作成したオブジェクトのハンドル (失敗した場合はnullptrを返却)
	//			  既に存在するオブジェクトに重なったり、エイリアスデータが不正な場合に失敗します
	//			  複数オブジェクトのエイリアスデータの場合は先頭のオブジェクトのハンドルが返却されます ※オブジェクトは全て作成されます
	OBJECT_HANDLE (*create_object_from_alias)(LPCSTR alias, int layer, int frame, int length);

	// 指定のフレーム番号以降にあるオブジェクトを検索します
	// ※フィルタプラグインから呼び出した場合は処理対象のシーンのオブジェクトを検索します
	// layer	: 検索対象のレイヤー番号
	// frame	: 検索を開始するフレーム番号
	// 戻り値	: 検索したオブジェクトのハンドル (見つからない場合はnullptrを返却)
	OBJECT_HANDLE (*find_object)(int layer, int frame);

	// オブジェクトに対象エフェクトが何個存在するかを取得します
	// object	: オブジェクトのハンドル
	// effect	: 対象のエフェクト名 (エイリアスファイルのeffect.nameの値)
	// 戻り値	: 対象エフェクトの数 ※存在しない場合は0
	int (*count_object_effect)(OBJECT_HANDLE object, LPCWSTR effect);

	// オブジェクトのレイヤー・フレーム情報を取得します
	// object	: オブジェクトのハンドル
	// 戻り値	: オブジェクトのレイヤー・フレーム情報
	OBJECT_LAYER_FRAME (*get_object_layer_frame)(OBJECT_HANDLE object);

	// オブジェクトのエイリアスデータを取得します
	// object	: オブジェクトのハンドル
	// 戻り値	: オブジェクトエイリアスデータ(UTF-8)へのポインタ (取得出来ない場合はnullptrを返却)
	// 			  オブジェクトエイリアスファイルと同じフォーマットになります
	//			  ※次に同一スレッドで文字列返却の関数を使うかコールバック処理の終了まで有効
	LPCSTR (*get_object_alias)(OBJECT_HANDLE object);

	// オブジェクトの設定項目の値を文字列で取得します
	// object	: オブジェクトのハンドル
	// effect	: 対象のエフェクト名 (エイリアスファイルのeffect.nameの値)
	//			  同じエフェクトが複数ある場合は":n"のサフィックスでインデックス指定出来ます (nは0からの番号)
	//			  get_object_item_value(object, L"ぼかし:1", L"範囲"); // 2個目のぼかしを対象とする
	// item		: 対象の設定項目の名称 (エイリアスファイルのキーの名称)
	// 戻り値	: 取得した設定値(UTF8)へのポインタ (取得出来ない場合はnullptrを返却)
	//			  エイリアスファイルの設定値と同じフォーマットになります
	//			  ※次に同一スレッドで文字列返却の関数を使うかコールバック処理の終了まで有効
	LPCSTR (*get_object_item_value)(OBJECT_HANDLE object, LPCWSTR effect, LPCWSTR item);

	// オブジェクトの設定項目の値を文字列で設定します (call_read_section利用不可)
	// object	: オブジェクトのハンドル
	// effect	: 対象のエフェクト名 (エイリアスファイルのeffect.nameの値)
	//			  同じエフェクトが複数ある場合は":n"のサフィックスでインデックス指定出来ます (nは0からの番号)
	//			  set_object_item_value(object, L"ぼかし:1", L"範囲", "1"); // 2個目のぼかしを対象とする
	// item		: 対象の設定項目の名称 (エイリアスファイルのキーの名称)
	// value	: 設定値(UTF8)
	//			  エイリアスファイルの設定値と同じフォーマットになります
	// 戻り値	: 設定出来た場合はtrue (対象が見つからない場合は失敗します)
	bool (*set_object_item_value)(OBJECT_HANDLE object, LPCWSTR effect, LPCWSTR item, LPCSTR value);

	// オブジェクトを移動します (call_read_section利用不可)
	// object	: オブジェクトのハンドル
	// layer	: 移動先のレイヤー番号
	// frame	: 移動先のフレーム番号
	// 戻り値	: 移動した場合はtrue (移動先にオブジェクトが存在する場合は失敗します)
	bool (*move_object)(OBJECT_HANDLE object, int layer, int frame);

	// オブジェクトを削除します (call_read_section利用不可)
	// ※同一編集セクション内で作成したオブジェクトは削除しないようにすること
	// object	: オブジェクトのハンドル
	void (*delete_object)(OBJECT_HANDLE object);

	// オブジェクト設定ウィンドウで選択されているオブジェクトのハンドルを取得します
	// 戻り値	: オブジェクトのハンドル (未選択の場合はnullptrを返却)　
	OBJECT_HANDLE (*get_focus_object)();

	// オブジェクト設定ウィンドウで選択するオブジェクトを設定します (call_read_section利用不可)
	// ※コールバック処理の終了時に設定されます
	// object	: オブジェクトのハンドル (nullptrを指定すると選択を解除します)
	void (*set_focus_object)(OBJECT_HANDLE object);

	// プロジェクトファイルのポインタを取得します (call_read_section利用不可)
	// EDIT_HANDLE	: 編集ハンドル
	// 戻り値		: プロジェクトファイル構造体へのポインタ
	//				  ※コールバック処理の終了まで有効
	PROJECT_FILE* (*get_project_file)(EDIT_HANDLE* edit);

	// 選択中オブジェクトのハンドルを取得します
	// index	: 選択中オブジェクトのインデックス(0〜)
	// 戻り値	: 指定インデックスのオブジェクトのハンドル (インデックスが範囲外の場合はnullptrを返却)
	OBJECT_HANDLE (*get_selected_object)(int index);

	// 選択中オブジェクトの数を取得します
	// 戻り値	: 選択中オブジェクトの数
	int (*get_selected_object_num)();

	// マウス座標のレイヤー・フレーム位置を取得します (call_read_section利用不可)
	// 最後のマウス移動のウィンドウメッセージの座標から計算します
	// ファイルD&D時のコールバック関数内で取得した場合はドロップ位置になります
	// layer	: レイヤー番号の格納先
	// frame	: フレーム番号の格納先
	// 戻り値	: マウス座標がレイヤー編集上の場合はtrue
	bool (*get_mouse_layer_frame)(int* layer, int* frame);

	// 指定のスクリーン座標のレイヤー・フレーム位置を取得します (call_read_section利用不可)
	// x,y		: 対象のスクリーン座標
	// layer	: レイヤー番号の格納先
	// frame	: フレーム番号の格納先
	// 戻り値	: スクリーン座標がレイヤー編集上の場合はtrue
	bool (*pos_to_layer_frame)(int x, int y, int* layer, int* frame);

	// 指定のメディアファイルがサポートされているかを確認します
	// file		: メディアファイルのパス
	// strict	: trueの場合は実際に読み込めるかを確認します
	//			  falseの場合は拡張子が対応しているかを確認します
	// 戻り値	: サポートされている場合はtrue
	bool (*is_support_media_file)(LPCWSTR file, bool strict);

	// 指定のメディアファイルの情報を取得します ※動画、音声、画像ファイル以外では取得出来ません
	// file			: メディアファイルのパス
	// info			: メディア情報の格納先へのポインタ
	// info_size	: メディア情報の格納先のサイズ ※MEDIA_INFOと異なる場合はサイズ分のみ取得されます
	// 戻り値		: 取得出来た場合はtrue
	bool (*get_media_info)(LPCWSTR file, MEDIA_INFO* info, int info_size);

	// 指定の位置にメディアファイルからオブジェクトを作成します (call_read_section利用不可)
	// file		: メディアファイルのパス
	// layer	: 作成するレイヤー番号
	// frame	: 作成するフレーム番号
	// length	: オブジェクトのフレーム数
	//			  フレーム数に0を指定した場合は長さや追加位置が自動調整されます
	// 戻り値	: 作成したオブジェクトのハンドル (失敗した場合はnullptrを返却)
	//			  既に存在するオブジェクトに重なったり、メディアファイルに対応していない場合は失敗します
	OBJECT_HANDLE (*create_object_from_media_file)(LPCWSTR file, int layer, int frame, int length);

	// 指定の位置にオブジェクトを作成します (call_read_section利用不可)
	// effect	: エフェクト名 (エイリアスファイルのeffect.nameの値)
	// layer	: 作成するレイヤー番号
	// frame	: 作成するフレーム番号
	// length	: オブジェクトのフレーム数
	//			  フレーム数に0を指定した場合は長さや追加位置が自動調整されます
	// 戻り値	: 作成したオブジェクトのハンドル (失敗した場合はnullptrを返却)
	//			  既に存在するオブジェクトに重なったり、指定エフェクトに対応していない場合は失敗します
	OBJECT_HANDLE (*create_object)(LPCWSTR effect, int layer, int frame, int length);

	// 現在のレイヤー・フレーム位置を設定します (call_read_section利用不可)
	// ※設定出来る範囲に調整されます
	// layer	: レイヤー番号
	// frame	: フレーム番号
	void (*set_cursor_layer_frame)(int layer, int frame);

	// レイヤー編集のレイヤー・フレームの表示開始位置を設定します (call_read_section利用不可)
	// ※設定出来る範囲に調整されます
	// layer	: 表示開始レイヤー番号
	// frame	: 表示開始フレーム番号
	void (*set_display_layer_frame)(int layer, int frame);

	// フレーム範囲選択を設定します (call_read_section利用不可)
	// ※設定出来る範囲に調整されます
	// start,end	: 開始終了フレーム番号
	//				  開始終了フレームの両方に-1を指定すると選択を解除します
	void (*set_select_range)(int start, int end);

	// グリッド(BPM)を設定します (call_read_section利用不可)
	// tempo	: テンポ
	// beat		: 拍子
	// offset	: 基準時間
	void (*set_grid_bpm)(float tempo, int beat, float offset);

	// オブジェクト名を取得します
	// object	: オブジェクトのハンドル
	// 戻り値	: オブジェクト名へのポインタ (標準の名前の場合はnullptrを返却)　
	//			  ※オブジェクトの編集をするかコールバック処理の終了まで有効
	LPCWSTR (*get_object_name)(OBJECT_HANDLE object);

	// オブジェクト名を設定します (call_read_section利用不可)
	// object	: オブジェクトのハンドル
	// name		: オブジェクト名 (nullptrか空文字を指定すると標準の名前になります)　
	void (*set_object_name)(OBJECT_HANDLE object, LPCWSTR name);

	// レイヤー名を取得します
	// layer	: レイヤー番号
	// 戻り値	: レイヤー名へのポインタ (標準の名前の場合はnullptrを返却)　
	//			  ※レイヤーの編集をするかコールバック処理の終了まで有効
	LPCWSTR (*get_layer_name)(int layer);

	// レイヤー名を設定します (call_read_section利用不可)
	// layer	: レイヤー番号
	// name		: レイヤー名 (nullptrか空文字を指定すると標準の名前になります)　
	void (*set_layer_name)(int layer, LPCWSTR name);

	// シーン名を取得します
	// 戻り値	: シーン名へのポインタ
	//			  ※シーンの編集をするかコールバック処理の終了まで有効
	LPCWSTR (*get_scene_name)();

	// シーン名を設定します (call_read_section利用不可)
	// ※シーンの操作は現状Undoに非対応です
	// name		: シーン名
	//			  ※シーン名は必須になります (nullptrや空文字の場合は変更しません)
	void (*set_scene_name)(LPCWSTR name);

	// シーンの解像度を設定します  (call_read_section利用不可)
	// ※シーンの操作は現状Undoに非対応です
	// width	: 横のサイズ
	// height	: 縦のサイズ
	void (*set_scene_size)(int width, int height);

	// シーンのフレームレートを設定します (call_read_section利用不可)
	// ※シーンの操作は現状Undoに非対応です
	// rate		: フレームレート
	// scale	: フレームレートのスケール
	void (*set_scene_frame_rate)(int rate, int scale);

	// シーンのサンプリングレートを設定します (call_read_section利用不可)
	// ※シーンの操作は現状Undoに非対応です
	// sample_rate	: サンプリングレート
	void (*set_scene_sample_rate)(int sample_rate);

	// レイヤーの表示・非表示状態を取得します
	// layer	: レイヤー番号
	// 戻り値	: レイヤーが表示状態の場合はtrue
	bool (*get_layer_enable)(int layer);

	// レイヤーの表示・非表示状態を設定します (call_read_section利用不可)
	// layer	: レイヤー番号
	// enable	: 設定するレイヤーの表示状態
	void (*set_layer_enable)(int layer, bool enable);

	// レイヤーのロック状態を取得します
	// layer	: レイヤー番号
	// 戻り値	: レイヤーがロック状態の場合はtrue
	bool (*get_layer_lock)(int layer);

	// レイヤーのロック状態を設定します (call_read_section利用不可)
	// layer	: レイヤー番号
	// lock		: 設定するレイヤーのロック状態
	void (*set_layer_lock)(int layer, bool lock);

	// オブジェクトの区間の数を取得します
	// object	: オブジェクトのハンドル
	// 戻り値	: 区間の数
	int (*get_object_section_num)(OBJECT_HANDLE object);

	// 選択中オブジェクトの区間の位置を取得します
	// 戻り値	: 区間の番号 (未選択の場合は-1を返却)
	int (*get_focus_object_section)();

	// オブジェクトの区間の開始フレーム番号を取得します
	// object	: オブジェクトのハンドル
	// section	: 区間の番号
	// 戻り値	: 区間の開始フレーム番号 (取得出来ない場合は-1を返却)
	int (*get_object_section_frame)(OBJECT_HANDLE object, int section);

	// 指定フレーム位置でのオブジェクトのトラックバー項目の値を取得します
	// ※フィルタプラグインから呼び出した場合は処理対象のシーンのオブジェクトのみ取得出来ます
	// object	: オブジェクトのハンドル
	// effect	: 対象のエフェクト名 (エイリアスファイルのeffect.nameの値)
	//			  同じエフェクトが複数ある場合は":n"のサフィックスでインデックス指定出来ます (nは0からの番号)
	// item		: 対象のトラックバー項目の名称 (エイリアスファイルのキーの名称)
	// frame	: 取得対象のフレーム番号 ※小数部でフレーム間の位置を指定出来ます
	// value	: トラックバー項目の値の格納先へのポインタ
	// 戻り値	: 設定出来た場合はtrue (対象が見つからない場合は失敗します)
	bool (*get_object_track_value)(OBJECT_HANDLE object, LPCWSTR effect, LPCWSTR item, double frame, double* value);

	// 指定フレーム位置でのオブジェクトのチェックボックス(セクション毎含む)項目の値を取得します
	// object	: オブジェクトのハンドル
	// effect	: 対象のエフェクト名 (エイリアスファイルのeffect.nameの値)
	//			  同じエフェクトが複数ある場合は":n"のサフィックスでインデックス指定出来ます (nは0からの番号)
	// item		: 対象のチェックボックス項目の名称 (エイリアスファイルのキーの名称)
	// frame	: 取得対象のフレーム番号 ※セクション毎チェックボックスの場合に利用
	// value	: チェックボックス項目の値の格納先へのポインタ
	// 戻り値	: 設定出来た場合はtrue (対象が見つからない場合は失敗します)
	bool (*get_object_check_value)(OBJECT_HANDLE object, LPCWSTR effect, LPCWSTR item, int frame, bool* value);

	// オブジェクトのトラックバー項目の情報を取得します
	// object		: オブジェクトのハンドル
	// effect		: 対象のエフェクト名 (エイリアスファイルのeffect.nameの値)
	//				  同じエフェクトが複数ある場合は":n"のサフィックスでインデックス指定出来ます (nは0からの番号)
	// item			: 対象のトラックバー項目の名称 (エイリアスファイルのキーの名称)
	// info			: トラックバー情報の格納先へのポインタ
	// info_size	: トラックバー情報の格納先のサイズ ※TRACK_INFOと異なる場合はサイズ分のみ取得されます
	// 戻り値		: 取得出来た場合はtrue (対象が見つからない場合は失敗します)
	bool (*get_object_track_info)(OBJECT_HANDLE object, LPCWSTR effect, LPCWSTR item, TRACK_INFO* info, int info_size);

	// 現在のパレット名を取得します
	// ラベル付きの場合は[ラベル名.パレット名]のフォーマットになります
	// 戻り値		: 現在のパレット名 ※コールバック処理の終了まで有効
	LPCWSTR (*get_palette_name)();

	// 指定のパレットの情報を取得します
	// name			: パレット名
	// info			: パレット情報の格納先へのポインタ
	// info_size	: パレット情報の格納先のサイズ ※PALETTE_INFOと異なる場合はサイズ分のみ取得されます
	// 戻り値		: 取得出来た場合はtrue (対象が見つからない場合は失敗します)
	bool (*get_palette_info)(LPCWSTR name, PALETTE_INFO* info, int info_size);

	// 登録されているフォントのDirectWriteのフォントのポインタを取得する (IDWriteFontのポインタを取得します) 
	// font		: フォント名 ※アプリケーション内の登録名
	// 戻り値	: IDWriteFontのポインタ (指定フォントが無い場合はnullptrを返却)
	IDWriteFont* (*get_font)(LPCWSTR font);

	// オブジェクトのトラックバーグループの所属アイテム名を取得します
	// object		: オブジェクトのハンドル
	// effect		: 対象のエフェクト名 (エイリアスファイルのeffect.nameの値)
	//				  同じエフェクトが複数ある場合は":n"のサフィックスでインデックス指定出来ます (nは0からの番号)
	// group_name	: 対象のトラックバーグループ項目の名称 (エイリアスファイルのキーの名称)
	// item_names	: 所属アイテム名の格納先へのポインタ
	// item_num		: 所属アイテム名の格納先の数
	// 戻り値		: 取得出来た所属アイテム名の数 (指定グループが無い場合は0を返却)
	//				  item_namesがnullptrの場合は所属アイテム数を返却します
	int (*get_object_track_group_names)(OBJECT_HANDLE object, LPCWSTR effect, LPCWSTR group_name, LPCWSTR* item_names, int item_num);

	// 新しい関数に差し替えるので廃止します
	int (*deprecated_get_grid_bpm_list)(BPM_INFO* bpm_list, int bpm_num);

	// 新しい関数に差し替えるので廃止します
	void (*deprecated_set_grid_bpm_list)(BPM_INFO* bpm_list, int bpm_num);

	// オブジェクトからエフェクトを検索します
	// object	: 検索対象のオブジェクトのハンドル
	// effect	: 検索するエフェクト名 (エイリアスファイルのeffect.nameの値)
	//			  同じエフェクトが複数ある場合は":n"のサフィックスでインデックス指定出来ます (nは0からの番号)
	//			  nullptrを指定すると先頭のエフェクトを取得します
	// 戻り値	: 検索したエフェクトのハンドル (見つからない場合はnullptrを返却)
	//			  ※エフェクトハンドルはエフェクトが破棄されるかコールバック処理の終了まで有効
	EFFECT_HANDLE (*find_effect)(OBJECT_HANDLE object, LPCWSTR effect);

	// オブジェクトからエフェクト一覧を取得します
	// object		: オブジェクトのハンドル
	// effect_list	: エフェクトのハンドルリストの格納先へのポインタ
	// effect_num	: エフェクトのハンドルリストの格納先の数
	// 戻り値		: 取得出来たエフェクトハンドルの数 (取得出来ない場合は0を返却)　
	//				  effect_listがnullptrの場合は所有しているエフェクトの数を返却します
	//				  ※エフェクトハンドルはエフェクトが破棄されるかコールバック処理の終了まで有効
	int (*get_effect_list)(OBJECT_HANDLE object, EFFECT_HANDLE* effect_list, int effect_num);

	// エフェクト名を取得します
	// effect	: エフェクトのハンドル
	// 戻り値	: エフェクト名へのポインタ (取得出来ない場合はnullptrを返却)　
	LPCWSTR (*get_effect_name)(EFFECT_HANDLE effect);

	// エフェクトの有効・無効状態を取得します
	// effect	: エフェクトのハンドル
	// 戻り値	: エフェクトが有効状態の場合はtrue
	bool (*get_effect_enable)(EFFECT_HANDLE effect);

	// エフェクトの有効・無効状態を設定します (call_read_section利用不可)
	// effect	: エフェクトのハンドル
	// enable	: 設定するエフェクトの有効・無効状態
	//			  ※エフェクトが出力項目(標準描画等)の場合は変更出来ません (常に有効状態)　
	void (*set_effect_enable)(EFFECT_HANDLE effect, bool enable);

	// エフェクトのロック状態を取得します
	// effect	: エフェクトのハンドル
	// 戻り値	: エフェクトがロック状態の場合はtrue
	bool (*get_effect_lock)(EFFECT_HANDLE effect);

	// エフェクトのロック状態を設定します (call_read_section利用不可)
	// effect	: エフェクトのハンドル
	// enable	: 設定するエフェクトのロック状態
	//			  ※エフェクトが音声の場合は変更出来ません
	//			  ※エフェクトが出力項目(標準描画等)の場合は変更出来ません (入力項目に同期)
	void (*set_effect_lock)(EFFECT_HANDLE effect, bool lock);

	// エフェクトの設定項目の値を文字列で取得します
	// effect	: エフェクトのハンドル
	// item		: 対象の設定項目の名称 (エイリアスファイルのキーの名称)
	// 戻り値	: 取得した設定値(UTF8)へのポインタ (取得出来ない場合はnullptrを返却)
	//			  エイリアスファイルの設定値と同じフォーマットになります
	//			  ※次に同一スレッドで文字列返却の関数を使うかコールバック処理の終了まで有効
	LPCSTR (*get_effect_item_value)(EFFECT_HANDLE effect, LPCWSTR item);

	// エフェクトの設定項目の値を文字列で設定します (call_read_section利用不可)
	// effect	: エフェクトのハンドル
	// item		: 対象の設定項目の名称 (エイリアスファイルのキーの名称)
	// value	: 設定値(UTF8)
	//			  エイリアスファイルの設定値と同じフォーマットになります
	// 戻り値	: 設定出来た場合はtrue (対象が見つからない場合は失敗します)
	bool (*set_effect_item_value)(EFFECT_HANDLE effect, LPCWSTR item, LPCSTR value);

	// 指定フレーム位置でのエフェクトのトラックバー項目の値を取得します
	// ※フィルタプラグインから呼び出した場合は処理対象のシーンのオブジェクトのみ取得出来ます
	// effect	: エフェクトのハンドル
	// item		: 対象のトラックバー項目の名称 (エイリアスファイルのキーの名称)
	// frame	: 取得対象のフレーム番号 ※小数部でフレーム間の位置を指定出来ます
	// value	: トラックバー項目の値の格納先へのポインタ
	// 戻り値	: 設定出来た場合はtrue (対象が見つからない場合は失敗します)
	bool (*get_effect_track_value)(EFFECT_HANDLE effect, LPCWSTR item, double frame, double* value);

	// 指定フレーム位置でのエフェクトのチェックボックス(セクション毎含む)項目の値を取得します
	// effect	: エフェクトのハンドル
	// item		: 対象のチェックボックス項目の名称 (エイリアスファイルのキーの名称)
	// frame	: 取得対象のフレーム番号 ※セクション毎チェックボックスの場合に利用
	// value	: チェックボックス項目の値の格納先へのポインタ
	// 戻り値	: 設定出来た場合はtrue (対象が見つからない場合は失敗します)
	bool (*get_effect_check_value)(EFFECT_HANDLE effect, LPCWSTR item, int frame, bool* value);

	// エフェクトのトラックバー項目の情報を取得します
	// effect		: エフェクトのハンドル
	// item			: 対象のトラックバー項目の名称 (エイリアスファイルのキーの名称)
	// info			: トラックバー情報の格納先へのポインタ
	// info_size	: トラックバー情報の格納先のサイズ ※TRACK_INFOと異なる場合はサイズ分のみ取得されます
	// 戻り値		: 取得出来た場合はtrue (対象が見つからない場合は失敗します)
	bool (*get_effect_track_info)(EFFECT_HANDLE effect, LPCWSTR item, TRACK_INFO* info, int info_size);

	// グリッド(BPM)のBPM情報一覧を取得します
	// bpm_list		: BPM情報リストの格納先へのポインタ
	// bpm_num		: BPM情報リストの格納先の数
	// bpm_size		: BPM情報構造体のサイズ ※BPM_INFOと異なる場合はサイズ分のみ取得されます
	// 戻り値		: 取得出来たBPM情報の数
	//				  bpm_listがnullptrの場合はグリッド(BPM)に設定されているBPM情報の数を返却します
	int (*get_grid_bpm_list)(BPM_INFO* bpm_list, int bpm_num, int bpm_size);

	// グリッド(BPM)のBPM情報一覧を設定します (call_read_section利用不可)
	// bpm_list		: 設定するBPM情報リストへのポインタ
	// bpm_num		: 設定するBPM情報リストの要素数
	// bpm_size		: BPM情報構造体のサイズ ※BPM_INFOと異なる場合はサイズ分のみ設定されます
	void (*set_grid_bpm_list)(BPM_INFO* bpm_list, int bpm_num, int bpm_size);

	// オブジェクトにエフェクトを追加します (call_read_section利用不可)
	// object	: エフェクトを追加するオブジェクトのハンドル
	// effect	: 追加するエフェクト名 (エイリアスファイルのeffect.nameの値)
	//			: ※エフェクトが入出力項目(図形や標準描画等)の場合は差し替えになります
	// 戻り値	: 追加したエフェクトのハンドル (追加出来ない場合はnullptrを返却)
	//			  ※エフェクトハンドルはエフェクトが破棄されるかコールバック処理の終了まで有効
	EFFECT_HANDLE (*create_effect)(OBJECT_HANDLE object, LPCWSTR effect);

	// オブジェクトからエフェクトを削除します (call_read_section利用不可)
	// object	: エフェクトを削除するオブジェクトのハンドル
	// effect	: 削除するエフェクトのハンドル
	// 戻り値	: 削除出来た場合はtrue
	bool (*delete_effect)(OBJECT_HANDLE object, EFFECT_HANDLE effect);

	// オブジェクトに中間点(区間)を追加します (call_read_section利用不可)
	// object	: 中間点を追加するオブジェクトのハンドル
	// frame	: 中間点を追加するフレーム番号
	// 戻り値	: 追加出来た場合はtrue
	bool (*create_object_section)(OBJECT_HANDLE object, int frame);

	// オブジェクトの中間点(区間)を削除します (call_read_section利用不可)
	// object	: 中間点を削除するオブジェクトのハンドル
	// section	: 削除する中間点の区間の番号 (開始位置が中間点の区間番号)
	// 戻り値	: 削除出来た場合はtrue
	bool (*delete_object_section)(OBJECT_HANDLE object, int section);

	// オブジェクトの区間の開始位置を移動します (call_read_section利用不可)
	// ※移動する区間番号(section)が区間数(最終区間+1)の場合は終了点を移動します
	// object	: 区間を移動するオブジェクトのハンドル
	// section	: 移動する区間の番号 (0〜区間数の値)
	// frame	: 移動先のフレーム番号 ※区間を跨ぐ移動は出来ません
	// 戻り値	: 移動出来た場合はtrue
	bool (*move_object_section)(OBJECT_HANDLE object, int section, int frame);

	// エフェクトの順序を移動します (call_read_section利用不可)
	// ※エフェクト種別がフィルタ効果の場合に順序を移動出来ます
	// object	: エフェクトの順序を移動するオブジェクトのハンドル
	// effect	: 順序を移動するエフェクトのハンドル
	// index	: 移動目標の順序のインデックス
	// 戻り値	: 移動処理後の順序のインデックス (対象が見つからない場合は-1を返却)
	int (*move_effect)(OBJECT_HANDLE object, EFFECT_HANDLE effect, int index);

	// エフェクトの汎用データ項目の値を取得します
	// effect	: エフェクトのハンドル
	// item		: 対象の設定項目の名称 (エイリアスファイルのキーの名称)
	// data		: 汎用データの格納先へのポインタ
	// size		: 汎用データの格納先のサイズ ※実際のサイズと異なる場合はサイズ分のみ取得されます
	// 戻り値	: 取得出来た汎用データのサイズ (取得出来ない場合は0を返却)
	//			  dataがnullptrの場合は汎用データのサイズを返却します
	int (*get_effect_data_value)(EFFECT_HANDLE effect, LPCWSTR item, void *data, int size);

	// エフェクトの汎用データ項目の値を設定します (call_read_section利用不可)
	// effect	: エフェクトのハンドル
	// item		: 対象の設定項目の名称 (エイリアスファイルのキーの名称)
	// data		: 設定する汎用データへのポインタ
	// size		: 設定する汎用データのサイズ
	// 戻り値	: 設定出来た場合はtrue (対象が見つからない場合は失敗します)
	bool (*set_effect_data_value)(EFFECT_HANDLE effect, LPCWSTR item, void* data, int size);

	// 編集データを編集済み状態に設定する ※通常は自動的に設定されます
	void (*set_edited_state)();

	// マークされているフレームの一覧を取得します
	// frame_list	: フレーム番号リストの格納先へのポインタ
	// frame_num	: フレーム番号リストの格納先の数
	// 戻り値		: 取得出来たフレーム番号の数
	//				  frame_listがnullptrの場合はマークされているフレームの数を返却します
	int (*get_mark_frame_list)(int* frame_list, int frame_num);

	// 指定フレームのマークのメモを取得します
 	// frame	: マークのメモを取得するフレームの番号
	// 戻り値	: マークのメモへのポインタ (取得出来ない場合はnullptrを返却)　
	//			  ※マークを編集するかコールバック処理の終了まで有効
	LPCWSTR (*get_mark_frame_memo)(int frame);

	// 指定フレームをマークします (call_read_section利用不可)
	// 既にマークされている場合はメモを更新します
	// frame	: マークを設定するフレームの番号
	// memo		: マークのメモ (nullptrを指定すると空を設定します)
	void (*set_mark_frame)(int frame, LPCWSTR memo);

	// 指定フレームのマークを解除します (call_read_section利用不可)
	// frame	: マークを解除するフレームの番号
	void (*clear_mark_frame)(int frame);

	// 指定フレームのマークを移動します (call_read_section利用不可)
	// frame	: マークを移動するフレームの番号
	// frame_to	: マークの移動先のフレームの番号
	// 戻り値	: 移動定出来た場合はtrue  (移動元がマーク未設定、移動先がマーク済みの場合は失敗します)
	bool (*move_mark_frame)(int frame, int frame_to);

	// 指定のパレットの情報を設定します (call_read_section利用不可)
	// ※パレットファイルの保存をします
	// name			: パレット名
	// info			: パレット情報へのポインタ
	// info_size	: パレット情報のサイズ ※PALETTE_INFOのサイズ
	// 戻り値		: 設定出来た場合はtrue (対象が見つからない場合は失敗します)
	bool (*set_palette_info)(LPCWSTR name, PALETTE_INFO* info, int info_size);

	// 指定のオブジェクトフラグの状態を取得します
	// object	: フラグを取得するオブジェクトのハンドル
	// type		: オブジェクトフラグの種別
	// 戻り値	: フラグが有効か？ (取得出来ない場合はfalseを返却)
	bool (*get_object_flag)(OBJECT_HANDLE object, OBJECT_FLAG_TYPE type);

	// 指定のオブジェクトフラグの状態を設定します (call_read_section利用不可)
	// object	: フラグを設定するオブジェクトのハンドル
	// type		: オブジェクトフラグの種別
	// flag		: フラグの状態
	void (*set_object_flag)(OBJECT_HANDLE object, OBJECT_FLAG_TYPE type, bool flag);

	// オブジェクトIDを取得します
	// object	: IDを取得するオブジェクトのハンドル
	// 戻り値	: オブジェクトID (取得出来ない場合は0を返却)
	int64_t (*get_object_id)(OBJECT_HANDLE object);

	// エフェクトIDを取得します
	// effect	: IDを取得するエフェクトのハンドル
	// 戻り値	: エフェクトID (取得出来ない場合は0を返却)
	int64_t (*get_effect_id)(EFFECT_HANDLE effect);

	// レイヤーの背景色を取得します
	// layer	: レイヤー番号
	// 戻り値	: レイヤーの背景色 ※デフォルト色の場合は透明色(0,0,0,0)を返却
	PIXEL_RGBA (*get_layer_color)(int layer);

	// レイヤーの背景色を設定します (call_read_section利用不可)
	// layer	: レイヤー番号
	// color	: レイヤーの背景色 ※aが255以外の場合はデフォルト色になります
	void (*set_layer_color)(int layer, PIXEL_RGBA color);

	// エフェクトのハンドルを取得します
	// object	: エフェクトハンドルを取得するオブジェクトのハンドル
	// index	: オブジェクトが保持しているエフェクトのインデックス
	// 戻り値	: エフェクトのハンドル (取得出来ない場合はnullptrを返却)
	//			  ※エフェクトハンドルはエフェクトが破棄されるかコールバック処理の終了まで有効
	EFFECT_HANDLE (*get_effect_handle)(OBJECT_HANDLE object, int index);

	// エフェクトの種別・フラグを取得します
	// effect	: 種別・フラグを取得するエフェクトのハンドル
	// type		: エフェクト種別の格納先へのポインタ (種別はEDIT_HANDLE::EFFECT_TYPE_XXXX)
	// flag		: エフェクトフラグの格納先へのポインタ (フラグはEDIT_HANDLE::EFFECT_FLAG_XXXX)
	// 戻り値	: 取得出来た場合はtrue
	bool (*get_effect_type_flag)(EFFECT_HANDLE effect, int* type, int* flag);

	// 指定エフェクトを保持しているオブジェクトのハンドルを取得します
	// effect	: エフェクトのハンドル
	// 戻り値	: オブジェクトのハンドル (取得出来ない場合はnullptrを返却)
	OBJECT_HANDLE (*get_object_handle)(EFFECT_HANDLE effect);

};

// 編集ハンドル構造体
// get_host_app_window(),get_direct3d_device()以外はRegisterPlugin処理内から利用出来ません
struct EDIT_HANDLE {
	// プロジェクトデータの編集をする為のコールバック関数(func_proc_edit)を呼び出します
	// 編集情報を排他制御する為に更新ロック状態のコールバック関数内で編集処理をする形になります
	// コールバック関数内で編集したオブジェクトは纏めてUndoに登録されます
	// コールバック関数はメインスレッドから呼ばれます
	// func_proc_edit	: 編集処理のコールバック関数
	// 戻り値			: trueなら成功
	//					  編集が出来ない場合(出力中やドラッグ編集中等)に失敗します
	bool (*call_edit_section)(void (*func_proc_edit)(EDIT_SECTION* edit));

	// call_edit_section()に引数paramを渡せるようにした関数です
	// param			: 任意のユーザーデータのポインタ
	bool (*call_edit_section_param)(void* param, void (*func_proc_edit)(void* param, EDIT_SECTION* edit));

	// 編集情報を取得します
	// 編集情報を排他制御する為に参照ロックします。※同一スレッドで既にロック状態の場合はそのまま取得します。
	// info			: 編集情報の格納先へのポインタ
	// info_size	: 編集情報の格納先のサイズ ※EDIT_INFOと異なる場合はサイズ分のみ取得されます
	void (*get_edit_info)(EDIT_INFO* info, int info_size);

	// ホストアプリケーションを再起動します
	void (*restart_host_app)();

	// エフェクト名の一覧をコールバック関数(func_proc_enum_effect)で取得します
	// param					: 任意のユーザーデータのポインタ
	// func_proc_enum_effect	: エフェクト名の取得処理のコールバック関数
	void (*enum_effect_name)(void* param, void (*func_proc_enum_effect)(void* param, LPCWSTR name, int type, int flag));
	// エフェクト種別 ※今後追加される可能性があります
	static constexpr int EFFECT_TYPE_FILTER		= 1;	// フィルタ効果
	static constexpr int EFFECT_TYPE_INPUT		= 2;	// メディア入力
	static constexpr int EFFECT_TYPE_TRANSITION = 3;	// シーンチェンジ
	static constexpr int EFFECT_TYPE_CONTROL	= 4;	// オブジェクト制御
	static constexpr int EFFECT_TYPE_OUTPUT		= 5;	// メディア出力
	// エフェクトフラグ ※今後追加される可能性があります
	static constexpr int EFFECT_FLAG_VIDEO		= 1;	// 画像フィルタの適用をサポート
	static constexpr int EFFECT_FLAG_AUDIO		= 2;	// 音声フィルタの適用をサポート
	static constexpr int EFFECT_FLAG_FILTER		= 4;	// フィルタオブジェクトをサポート
	static constexpr int EFFECT_FLAG_CAMERA		= 8;	// カメラ効果の適用をサポート

	// モジュール情報の一覧をコールバック関数(func_proc_enum_module)で取得します
	// param					: 任意のユーザーデータのポインタ
	// func_proc_enum_module	: モジュール情報の取得処理のコールバック関数
	void (*enum_module_info)(void* param, void (*func_proc_enum_module)(void* param, MODULE_INFO* info));

	// ホストアプリケーションのメインウィンドウのハンドルを取得します
	HWND (*get_host_app_window)();

	// 編集状態を取得します
	int (*get_edit_state)();
	static constexpr int EDIT_STATE_EDIT = 0;	// 編集中
	static constexpr int EDIT_STATE_PLAY = 1;	// プレビュー再生中
	static constexpr int EDIT_STATE_SAVE = 2;	// ファイル出力中

	// プロジェクトデータを参照する為のコールバック関数(func_proc_read_section)を呼び出します
	// 参照中にデータが更新されないように参照ロック状態のコールバック関数内で処理をする形になります
	// EDIT_SECTIONの更新系の関数等は利用出来ません ※EDIT_SECTIONの各項目に記載しています
	// コールバック関数は呼び出し元と同じスレッドで呼ばれます
	// func_proc_read_section	: コールバック関数
	// 戻り値					: trueなら成功
	//							  参照が出来ない場合(出力中等)に失敗します
	bool (*call_read_section)(void (*func_proc_read_section)(EDIT_SECTION* edit));

	// call_read_section()に引数paramを渡せるようにした関数です
	// param			: 任意のユーザーデータのポインタ
	bool (*call_read_section_param)(void* param, void (*func_proc_read_section)(void* param, EDIT_SECTION* edit));

	// エフェクトの設定項目の一覧をコールバック関数(func_proc_enum_effect_item)で取得します
	// effect						: 対象のエフェクト名 (エイリアスファイルのeffect.nameの値)
	// param						: 任意のユーザーデータのポインタ
	// func_proc_enum_effect_item	: エフェクトの設定項目の取得処理のコールバック関数
	// 戻り値						: 取得出来た場合はtrue (対象が見つからない場合は失敗します)
	bool (*enum_effect_item)(LPCWSTR effect, void* param, void (*func_proc_enum_effect_item)(void* param, LPCWSTR name, int type));
	// 設定項目種別 ※今後追加される可能性があります
	static constexpr int EFFECT_ITEM_TYPE_INTEGER	= 1;	// 整数
	static constexpr int EFFECT_ITEM_TYPE_NUMBER	= 2;	// 数値(トラックバー)
	static constexpr int EFFECT_ITEM_TYPE_CHECK		= 3;	// チェックボックス
	static constexpr int EFFECT_ITEM_TYPE_TEXT		= 4;	// テキスト
	static constexpr int EFFECT_ITEM_TYPE_STRING	= 5;	// 文字列
	static constexpr int EFFECT_ITEM_TYPE_FILE		= 6;	// ファイル
	static constexpr int EFFECT_ITEM_TYPE_COLOR		= 7;	// 色
	static constexpr int EFFECT_ITEM_TYPE_SELECT	= 8;	// リスト選択
	static constexpr int EFFECT_ITEM_TYPE_SCENE		= 9;	// シーン
	static constexpr int EFFECT_ITEM_TYPE_RANGE		= 10;	// レイヤー範囲
	static constexpr int EFFECT_ITEM_TYPE_COMBO		= 11;	// リストと文字の複合
	static constexpr int EFFECT_ITEM_TYPE_MASK		= 12;	// マスク
	static constexpr int EFFECT_ITEM_TYPE_FONT		= 13;	// フォント
	static constexpr int EFFECT_ITEM_TYPE_FIGURE	= 14;	// 図形
	static constexpr int EFFECT_ITEM_TYPE_DATA		= 15;	// データ
	static constexpr int EFFECT_ITEM_TYPE_FOLDER	= 16;	// フォルダ
	static constexpr int EFFECT_ITEM_TYPE_NUMBER_GROUP	= 17;	// 数値(トラックバー)グループ
	static constexpr int EFFECT_ITEM_TYPE_GROUP			= 18;	// 設定グループ(明示的なグループのみ) ※設定値無し
	static constexpr int EFFECT_ITEM_TYPE_SEPARATOR		= 19;	// セパレーター ※設定値無し
	static constexpr int EFFECT_ITEM_TYPE_COLOR_LIST	= 20;	// 色リスト

	// 現在のシーンの映像のレンダリングをします
	// この関数はレンダリングのタスクを追加するのみで完了します
	// レンダリング完了時はイベント通知スレッドからコールバック関数が呼ばれます
	// frame						: レンダリング対象のフレーム番号
	// param						: 任意のユーザーデータのポインタ
	// func_proc_rendering_video	: レンダリング完了時に呼ばれるコールバック関数
	//	buffer						: レンダリングした画像データへのポインタ ※PIXEL_RGBA形式
	//	width,height				: レンダリングした画像サイズ
	//	pitch						: レンダリングした画像データの横1ラインのバイト数
	// 戻り値						: レンダリング要求が成功した場合はtrue (出力中等は失敗します)
	bool (*rendering_scene_video)(int frame, void* param, void (*func_proc_rendering_video)(void* param, int frame, const void* buffer, int width, int height, int pitch));

	// 現在のシーンの音声のレンダリングをします
	// この関数はレンダリングのタスクを追加するのみで完了します
	// レンダリング完了時はイベント通知スレッドからコールバック関数が呼ばれます
	// frame						: レンダリング対象のフレーム番号
	// param						: 任意のユーザーデータのポインタ
	// func_proc_rendering_audio	: レンダリング完了時に呼ばれるコールバック関数
	//	buffer0						: レンダリングした音声データ(左チャンネル)へのポインタ ※PCM(float)32bit形式
	//	buffer1						: レンダリングした音声データ(右チャンネル)へのポインタ ※PCM(float)32bit形式
	//	sample_num					: レンダリングした音声のサンプル数
	// 戻り値						: レンダリング要求が成功した場合はtrue (出力中等は失敗します)
	bool (*rendering_scene_audio)(int frame, void* param, void (*func_proc_rendering_audio)(void* param, int frame, const float* buffer0, const float* buffer1, int sample_num));

	// レンダリング中のタスクが全て完了するまで待機します
	// ※参照ロック、編集ロック状態で呼び出すとデッドロックする可能性があります
	void (*wait_rendering_task)();

	// フォント名の一覧をコールバック関数(func_proc_enum_font)で取得します
	// param				: 任意のユーザーデータのポインタ
	// func_proc_enum_font	: フォント名の取得処理のコールバック関数
	void (*enum_font_name)(void* param, void (*func_proc_enum_font)(void* param, LPCWSTR name));

	// パレット名の一覧をコールバック関数(func_proc_enum_palette)で取得します
	// パレット情報を排他制御する為に参照ロックします。※同一スレッドで既にロック状態の場合はそのまま取得します。
	// param					: 任意のユーザーデータのポインタ
	// func_proc_enum_palette	: パレット名の取得処理のコールバック関数
	void (*enum_palette_name)(void* param, void (*func_proc_enum_palette)(void* param, LPCWSTR name));

	// 指定のオブジェクトの映像のレンダリングをします
	// この関数はレンダリングのタスクを追加するのみで完了します
	// レンダリング完了時はイベント通知スレッドからコールバック関数が呼ばれます
	// object						: レンダリング対象のオブジェクトのハンドル
	// frame						: レンダリング対象のフレーム番号
	// apply_effect					: 追加のフィルタ効果を反映するか？ ※グループ制御の追加効果は反映されません
	// param						: 任意のユーザーデータのポインタ
	// func_proc_rendering_video	: レンダリング完了時に呼ばれるコールバック関数
	//	buffer						: レンダリングした画像データへのポインタ ※PIXEL_RGBA形式
	//	width,height				: レンダリングした画像サイズ
	//	pitch						: レンダリングした画像データの横1ラインのバイト数
	// 戻り値						: レンダリング要求が成功した場合はtrue (対象外のオブジェクトや出力中等は失敗します)
	bool (*rendering_object_video)(OBJECT_HANDLE object, int frame, bool apply_effect, void* param, void (*func_proc_rendering_video)(void* param, int frame, const void* buffer, int width, int height, int pitch));

	// 指定のオブジェクトの音声のレンダリングをします
	// この関数はレンダリングのタスクを追加するのみで完了します
	// レンダリング完了時はイベント通知スレッドからコールバック関数が呼ばれます
	// object						: レンダリング対象のオブジェクトのハンドル
	// frame						: レンダリング対象のフレーム番号
	// apply_effect					: 追加のフィルタ効果を反映するか？ ※グループ制御の追加効果は反映されません
	// param						: 任意のユーザーデータのポインタ
	// func_proc_rendering_audio	: レンダリング完了時に呼ばれるコールバック関数
	//	buffer0						: レンダリングした音声データ(左チャンネル)へのポインタ ※PCM(float)32bit形式
	//	buffer1						: レンダリングした音声データ(右チャンネル)へのポインタ ※PCM(float)32bit形式
	//	sample_num					: レンダリングした音声のサンプル数
	// 戻り値						: レンダリング要求が成功した場合はtrue (出力中等は失敗します)
	bool (*rendering_object_audio)(OBJECT_HANDLE object, int frame, bool apply_effect, void* param, void (*func_proc_rendering_audio)(void* param, int frame, const float* buffer0, const float* buffer1, int sample_num));

	// 指定の設定項目が所属するグループの所属アイテム名を取得します
	// グループ項目を直接指定することも出来ます (item_indexにはnullptrを指定します)
	// effect		: 対象のエフェクト名 (エイリアスファイルのeffect.nameの値)
	// item			: 対象の設定項目の名称 (エイリアスファイルのキーの名称)
	// item_names	: グループの所属アイテム名の格納先へのポインタ
	// item_num		: グループの所属アイテム名の格納先の数
	// item_index	: 対象の設定項目のグループ内のインデックスの格納先へのポインタ (nullptrの場合は格納しません)
	// 戻り値		: 取得出来た所属アイテム名の数 (グループに所属していない場合は0を返却)
	//				  item_namesがnullptrの場合は所属アイテム数を返却します
	int (*get_effect_item_group_names)(LPCWSTR effect, LPCWSTR item, LPCWSTR* item_names, int item_num, int* item_index);

	// シーン名の一覧をコールバック関数(func_proc_enum_scene)で取得します
	// シーン情報を排他制御する為に参照ロックします。※同一スレッドで既にロック状態の場合はそのまま取得します。
	// param				: 任意のユーザーデータのポインタ
	// func_proc_enum_scene	: シーン名の取得処理のコールバック関数
	void (*enum_scene_name)(void* param, void (*func_proc_enum_scene)(void* param, LPCWSTR name, int scene_id));

	// 指定のシーンに切り替えます
	// 参照ロック、編集ロック状態では利用出来ません
	// scene_id	: シーンのID
	// 戻り値	: 成功した場合はtrue (シーンが存在しない場合や出力中等は失敗します)
	bool (*select_scene)(int scene_id);

	// シーンを作成します (作成したシーンに切り替わります)
	// 参照ロック、編集ロック状態では利用出来ません
	// name				: シーン名
	// label			: シーンのラベル (nullptrか空文字を指定するとラベル無し)　
	// width, height	: シーンの解像度
	// rate, scale		: シーンのフレームレート
	// sample_rate		: シーンのサンプリングレート
	// background		: シーンの背景色 (background.aが255以外の場合は透明色)
	// 戻り値			: 成功した場合はtrue (出力中等は失敗します)
	bool (*create_scene)(LPCWSTR name, LPCWSTR label, int width, int height, int rate, int scale, int sample_rate, EDIT_INFO::COLOR background);

	// プロジェクトを新規作成します
	// 参照ロック、編集ロック状態では利用出来ません
	// width, height	: シーンの解像度
	// rate, scale		: シーンのフレームレート
	// sample_rate		: シーンのサンプリングレート
	// background		: シーンの背景色 (background.aが255以外の場合は透明色)
	// show_confirm		: 現在のプロジェクトの保存・キャンセルの確認ダイアログを表示する
	// 戻り値			: 成功した場合はtrue (出力中等は失敗します)
	bool (*create_project)(int width, int height, int rate, int scale, int sample_rate, EDIT_INFO::COLOR background, bool show_confirm);

	// 指定のプロジェクトファイルを開きます
	// 参照ロック、編集ロック状態では利用出来ません
	// file			: プロジェクトファイルのパス
	// show_confirm	: 現在のプロジェクトの保存・キャンセルの確認ダイアログを表示する
	// 戻り値		: 成功した場合はtrue (出力中等は失敗します)
	bool (*open_project_file)(LPCWSTR file, bool show_confirm);

	// 指定のプロジェクトファイルへ保存します (自動バックアップと同じ処理で保存されます)　
	// 参照ロック、編集ロック状態では利用出来ません
	// file			: プロジェクトファイルのパス
	// 戻り値		: 成功した場合はtrue (出力中等は失敗します)
	bool (*save_project_file)(LPCWSTR file);

	// 現在のシーンを出力プラグインでファイル出力します
	// この関数はファイル出力を開始するのみで完了します
	// 参照ロック、編集ロック状態では利用出来ません
	// file					: 出力ファイルのパス
	// output_plugin		: 出力プラグイン名
	// func_project_config	: 出力開始時にプロジェクトのファイル出力設定を反映させるコールバック関数 (nullptrなら呼ばれません)
	//						  ※出力プラグインのFLAG_PROJECT_CONFIGが有効の場合にfunc_save_project_config()と同じ設定をすることで反映出来ます
	// 戻り値				: 成功した場合はtrue (出力中等は失敗します)
	bool (*output_file)(LPCWSTR file, LPCWSTR output_plugin, void* param, void (*func_project_config)(void* param, PROJECT_FILE* project));

	// 高DPIの拡大比率を取得します
	// 戻り値	: 高DPIの拡大比率
	float (*get_high_dpi_ratio)();

	// ホストアプリケーションで利用するDirect3Dデバイスを取得します
	ID3D11Device3* (*get_direct3d_device)();

	// 図形名の一覧をコールバック関数(func_proc_enum_figure)で取得します
	// param					: 任意のユーザーデータのポインタ
	// func_proc_enum_figure	: 図形名の取得処理のコールバック関数
	void (*enum_figure_name)(void* param, void (*func_proc_enum_figure)(void* param, LPCWSTR name));

	// ワイプ名の一覧をコールバック関数(func_proc_enum_transition)で取得します
	// param						: 任意のユーザーデータのポインタ
	// func_proc_enum_transition	: ワイプ名の取得処理のコールバック関数
	void (*enum_transition_name)(void* param, void (*func_proc_enum_transition)(void* param, LPCWSTR name));
	
};

//----------------------------------------------------------------------------------

// プロジェクトファイル構造体
// プロジェクトファイルのロード、セーブのコールバックや編集のコールバック関数内で利用出来ます
// プロジェクトの保存データはプラグイン毎のデータ領域になります
// ※テーブル指定の関数はキー名を"table[key]"に置き換えて処理する形の実装になります
struct PROJECT_FILE {
	// プロジェクトに保存されている文字列(UTF-8)を取得します
	// key		: キー名(UTF-8)
	// 戻り値	: 取得した文字列へのポインタ (未設定の場合はnullptr)
	//			  ※コールバック処理の終了まで有効
	LPCSTR (*get_param_string)(LPCSTR key);

	// プロジェクトに文字列(UTF-8)を保存します
	// key		: キー名(UTF-8)
	// value	: 保存する文字列(UTF-8)
	void (*set_param_string)(LPCSTR key, LPCSTR value);

	// プロジェクトに保存されているバイナリデータを取得します
	// key		: キー名(UTF-8)
	// data		: 取得するデータの格納先へのポインタ
	// size		: 取得するデータのサイズ (保存されているサイズと異なる場合は失敗します)
	// 戻り値	: 正しく取得出来た場合はtrue
	bool (*get_param_binary)(LPCSTR key, void* data, int size);

	// プロジェクトにバイナリデータを保存します
	// key		: キー名(UTF-8)
	// data		: 保存するデータへのポインタ
	// size		: 保存するデータのサイズ (4096バイト以下)
	void (*set_param_binary)(LPCSTR key, void* data, int size);

	// プロジェクトに保存されているデータを全て削除します
	void (*clear_params)();

	// プロジェクトファイルのパスを取得します
	// key		: キー名(UTF-8)
	// 戻り値	: プロジェクトファイルパスへのポインタ (ファイルパスは未設定の場合があります)
	//			  ※コールバック処理の終了まで有効
	LPCWSTR (*get_project_file_path)();

	// プロジェクトに保存されているデータを削除します
	// key		: キー名(UTF-8)
	void (*clear_param)(LPCSTR key);

	// プロジェクトに保存されているテーブルの文字列(UTF-8)を取得します
	// table	: テーブル名(UTF-8)
	// key		: キー名(UTF-8)
	// 戻り値	: 取得した文字列へのポインタ (未設定の場合はnullptr)
	//			  ※コールバック処理の終了まで有効
	LPCSTR (*get_param_table_string)(LPCSTR table, LPCSTR key);

	// プロジェクトにテーブルの文字列(UTF-8)を保存します
	// table	: テーブル名(UTF-8)
	// key		: キー名(UTF-8)
	// value	: 保存する文字列(UTF-8)
	void (*set_param_table_string)(LPCSTR table, LPCSTR key, LPCSTR value);

	// プロジェクトに保存されているテーブルのバイナリデータを取得します
	// table	: テーブル名(UTF-8)
	// key		: キー名(UTF-8)
	// data		: 取得するデータの格納先へのポインタ
	// size		: 取得するデータのサイズ (保存されているサイズと異なる場合は失敗します)
	// 戻り値	: 正しく取得出来た場合はtrue
	bool (*get_param_table_binary)(LPCSTR table, LPCSTR key, void* data, int size);

	// プロジェクトにテーブルのバイナリデータを保存します
	// table	: テーブル名(UTF-8)
	// key		: キー名(UTF-8)
	// data		: 保存するデータへのポインタ
	// size		: 保存するデータのサイズ (4096バイト以下)
	void (*set_param_table_binary)(LPCSTR table, LPCSTR key, void* data, int size);

	// プロジェクトに保存されているテーブルを削除します
	// table	: テーブル名(UTF-8)
	void (*clear_param_table)(LPCSTR table);

};

//----------------------------------------------------------------------------------

// ホストアプリケーション構造体
struct HOST_APP_TABLE {
	// プラグインの情報を設定する
	// information	: プラグインの情報
	// ※現在はGetCommonPluginTable()を利用する方法が推奨になります
	void (*set_plugin_information)(LPCWSTR information);

	// 入力プラグインを登録する
	// input_plugin_table	: 入力プラグイン構造体
	void (*register_input_plugin)(INPUT_PLUGIN_TABLE* input_plugin_table);

	// 出力プラグインを登録する
	// output_plugin_table	: 出力プラグイン構造体
	void (*register_output_plugin)(OUTPUT_PLUGIN_TABLE* output_plugin_table);

	// フィルタプラグインを登録する
	// filter_plugin_table	: フィルタプラグイン構造体
	// ※FLAG_USERDATAを利用する場合は編集リソースが破棄されてからUninitializePlugin()が呼ばれます
	void (*register_filter_plugin)(FILTER_PLUGIN_TABLE* filter_plugin_table);

	// スクリプトモジュールを登録する
	// script_module_table	: スクリプトモジュール構造体
	void (*register_script_module)(SCRIPT_MODULE_TABLE* script_module_table);

	// インポートメニューを登録する (ウィンドウメニューのファイルに追加されます)
	// name				: インポートメニューの名称
	// func_proc_import	: インポートメニュー選択時のコールバック関数
	void (*register_import_menu)(LPCWSTR name, void (*func_proc_import)(EDIT_SECTION* edit));

	// エクスポートメニューを登録する (ウィンドウメニューのファイルに追加されます)
	// name				: エクスポートメニューの名称
	// func_proc_export	: エクスポートメニュー選択時のコールバック関数
	void (*register_export_menu)(LPCWSTR name, void (*func_proc_export)(EDIT_SECTION* edit));

	// ウィンドウクライアントを登録する
	// name		: ウィンドウの名称
	// hwnd		: ウィンドウハンドル
	// ウィンドウにはWS_CHILDが追加され親ウィンドウが設定されます ※WS_POPUPは削除されます
	void (*register_window_client)(LPCWSTR name, HWND hwnd);

	// プロジェクトデータ編集用のハンドルを取得します
	// 戻り値	: 編集ハンドル
	EDIT_HANDLE* (*create_edit_handle)();

	// プロジェクトファイルをロードした直後に呼ばれる関数を登録する ※プロジェクトの初期化時にも呼ばれます
	// func_project_load	: プロジェクトファイルのロード時のコールバック関数
	void (*register_project_load_handler)(void (*func_project_load)(PROJECT_FILE* project));

	// プロジェクトファイルをセーブする直前に呼ばれる関数を登録する
	// func_project_save	: プロジェクトファイルのセーブ時のコールバック関数
	void (*register_project_save_handler)(void (*func_project_save)(PROJECT_FILE* project));

	// レイヤーメニューを登録する (レイヤー編集でオブジェクト未選択時の右クリックメニューに追加されます)
	// name					: レイヤーメニューの名称 ※名称に'\'を入れると表示を複数階層に出来ます
	// func_proc_layer_menu	: レイヤーメニュー選択時のコールバック関数
	void (*register_layer_menu)(LPCWSTR name, void (*func_proc_layer_menu)(EDIT_SECTION* edit));

	// オブジェクトメニューを登録する (レイヤー編集でオブジェクト選択時の右クリックメニューに追加されます)
	// name						: オブジェクトメニューの名称 ※名称に'\'を入れると表示を複数階層に出来ます
	// func_proc_object_menu	: オブジェクトメニュー選択時のコールバック関数
	void (*register_object_menu)(LPCWSTR name, void (*func_proc_object_menu)(EDIT_SECTION* edit));

	// 設定メニューを登録する
	// 設定メニューの登録後にウィンドウクライアントを登録するとシステムメニューに「設定」が追加されます
	// name				: 設定メニューの名称
	// func_config		: 設定メニュー選択時のコールバック関数
	void (*register_config_menu)(LPCWSTR name, void (*func_config)(HWND hwnd, HINSTANCE dll_hinst));

	// 編集メニューを登録する
	// name					: 編集メニューの名称 ※名称に'\'を入れると表示を階層に出来ます
	// func_proc_edit_menu	: 編集メニュー選択時のコールバック関数
	void (*register_edit_menu)(LPCWSTR name, void (*func_proc_edit_menu)(EDIT_SECTION* edit));

	// キャッシュを破棄の操作時に呼ばれる関数を登録する
	// func_proc_clear_cache	: キャッシュの破棄時のコールバック関数
	void (*register_clear_cache_handler)(void (*func_proc_clear_cache)(EDIT_SECTION* edit));

	// シーンを変更した直後に呼ばれる関数を登録する ※シーンの設定情報が更新された時にも呼ばれます
	// func_proc_change_scene	: シーン変更時のコールバック関数
	void (*register_change_scene_handler)(void (*func_proc_change_scene)(EDIT_SECTION* edit));

	// インポートメニューを登録する (ウィンドウメニューのファイルに追加されます)
	// 引数paramを渡して編集セクションにしないでコールバックを呼び出します
	// name				: インポートメニューの名称
	// param			: 任意のユーザーデータのポインタ
	// func_proc_import	: インポートメニュー選択時のコールバック関数
	void (*register_import_menu_param)(LPCWSTR name, void* param, void (*func_proc_import)(void* param));

	// エクスポートメニューを登録する (ウィンドウメニューのファイルに追加されます)
	// 引数paramを渡して編集セクションにしないでコールバックを呼び出します
	// name				: エクスポートメニューの名称
	// param			: 任意のユーザーデータのポインタ
	// func_proc_export	: エクスポートメニュー選択時のコールバック関数
	void (*register_export_menu_param)(LPCWSTR name, void* param, void (*func_proc_export)(void* param));

	// レイヤーメニューを登録する (レイヤー編集でオブジェクト未選択時の右クリックメニューに追加されます)
	// 引数paramを渡して編集セクションにしないでコールバックを呼び出します
	// name					: レイヤーメニューの名称 ※名称に'\'を入れると表示を複数階層に出来ます
	// param				: 任意のユーザーデータのポインタ
	// func_proc_layer_menu	: レイヤーメニュー選択時のコールバック関数
	void (*register_layer_menu_param)(LPCWSTR name, void* param, void (*func_proc_layer_menu)(void* param));

	// オブジェクトメニューを登録する (レイヤー編集でオブジェクト選択時の右クリックメニューに追加されます)
	// 引数paramを渡して編集セクションにしないでコールバックを呼び出します
	// name						: オブジェクトメニューの名称 ※名称に'\'を入れると表示を複数階層に出来ます
	// param					: 任意のユーザーデータのポインタ
	// func_proc_object_menu	: オブジェクトメニュー選択時のコールバック関数
	void (*register_object_menu_param)(LPCWSTR name, void* param, void (*func_proc_object_menu)(void* param));

	// 編集メニューを登録する
	// 引数paramを渡して編集セクションにしないでコールバックを呼び出します
	// name					: 編集メニューの名称 ※名称に'\'を入れると表示を階層に出来ます
	// param				: 任意のユーザーデータのポインタ
	// func_proc_edit_menu	: 編集メニュー選択時のコールバック関数
	void (*register_edit_menu_param)(LPCWSTR name, void* param, void (*func_proc_edit_menu)(void* param));

	// ファイルをD&Dした時に呼ばれる関数を登録する
	// name					: ドラッグ時のツールチップや入力プラグインの設定で表示する名称
	// filefilter			: D&Dに対応するファイルフィルタ
	// func_proc_file_drop	: ファイルをD&Dした時のコールバック関数
	void (*register_file_drop_handler)(LPCWSTR name, LPCWSTR filefilter, void (*func_proc_file_drop)(EDIT_SECTION* edit, LPCWSTR file));

	// ファイルをD&Dした時に呼ばれる関数を登録する
	// 引数paramを渡して編集セクションにしないでコールバックを呼び出します
	// name					: ドラッグ時のツールチップや入力プラグインの設定で表示する名称
	// filefilter			: D&Dに対応するファイルフィルタ
	// param				: 任意のユーザーデータのポインタ
	// func_proc_file_drop	: ファイルをD&Dした時のコールバック関数
	void (*register_file_drop_param_handler)(LPCWSTR name, LPCWSTR filefilter, void* param, void (*func_proc_file_drop)(void* param, LPCWSTR file));

	// オブジェクト編集の設定項目メニューを登録する (オブジェクト編集の右クリックメニューに追加されます)
	// name						: 設定項目メニューの名称 ※名称に'\'を入れると表示を複数階層に出来ます
	// allow_effect_only		: エフェクトのみを許可するか? ※trueの場合はitemがnullptrで呼ばれるケースを許可します
	// func_proc_item_menu		: 設定項目メニュー選択時のコールバック関数
	// ※コールバック関数の引数はget_object_item_value()の引数と同じ形式になります
	void (*register_object_item_menu)(LPCWSTR name, bool allow_effect_only, void (*func_proc_item_menu)(EDIT_SECTION* edit, OBJECT_HANDLE object, LPCWSTR effect, LPCWSTR item));

	// オブジェクト編集の設定項目メニューを登録する (オブジェクト編集の右クリックメニューに追加されます)
	// 引数paramを渡して編集セクションにしないでコールバックを呼び出します
	// name						: 設定項目メニューの名称 ※名称に'\'を入れると表示を複数階層に出来ます
	// allow_effect_only		: エフェクトのみを許可するか? ※trueの場合はitemがnullptrで呼ばれるケースを許可します
	// param					: 任意のユーザーデータのポインタ
	// func_proc_item_menu		: 設定項目メニュー選択時のコールバック関数
	// ※コールバック関数の引数はget_object_item_value()の引数と同じ形式になります
	void (*register_object_item_menu_param)(LPCWSTR name, bool allow_effect_only, void* param, void (*func_proc_item_menu)(void* param, OBJECT_HANDLE object, LPCWSTR effect, LPCWSTR item));

	// スクリプトモジュールをモジュール名を指定して登録する
	// script_module_table	: スクリプトモジュール構造体
	// module_name			: モジュール名
	void (*register_script_module_name)(SCRIPT_MODULE_TABLE* script_module_table, LPCWSTR module_name);

	// フォントコレクションを登録する
	// collection	: フォントコレクション (IDWriteFontCollectionのポインタ)
	//				  ※DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED)から作成したものが利用出来ると思います
	void (*register_font_collection)(IDWriteFontCollection* collection);

	// 指定のイベントのコールバック関数を登録する
	// コールバック関数はイベント通知スレッドから呼ばれます
	// イベント処理からcall_edit_section()は利用出来ません
	// event			: イベント種別
	// func_proc_event	: イベント処理のコールバック関数
	void (*register_event_listener)(EVENT_TYPE type, void* param, void (*func_proc_event)(void* param));

};

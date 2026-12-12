# 変更履歴

## 2026/12/12

- \[auf2] FILTER_ITEM_COLOR_LISTのメンバをスネークケースに修正
- \[auf2] FILTER_ITEM_COLORで未指定等のフラグ設定が出来るように修正
- \[auf2] set_anchor_target()の引数の型を変更
- \[auf2] FILTER_PROC_VIDEOにget_camera_param()を追加

## 2026/12/6

- \[auf2] FILTER_ITEM_COLOR_LISTの定義を修正
- \[aux2] enum_effect_name()のエフェクトフラグの内容を調整
- \[aux2] EDIT_SECTIONにget_object_handle()を追加
- \[auf2] ANCHOR_HANDLEにset_anchor_target(),FLAG_SNAPを追加
- \[auf2] FILTER_ITEM_FONT,FILTER_ITEM_FIGUREを追加
- \[auf2] FILTER_PROC_VIDEOにexec_multi_object()を追加
- \[auf2] サンプルフィルタプラグインを更新

## 2026/11/28

- \[auf2] FILTER_ITEM_COLOR_LISTでFIXED_COLOR_NUMフラグを設定した場合に最大数で固定するように変更
- \[aux2] EDIT_HANDLEにenum_figure_name(),enum_transition_name()を追加
- \[auf2] ANCHOR_SECTIONにset_filter_item_track_value()を追加
- \[auf2] ANCHOR_HANDLEのset_anchor_move_point(),set_anchor_line()の引数を変更して幾つかの関数を追加
- \[auf2] サンプルフィルタプラグインを更新

## 2026/11/21

- \[auf2] draw_poly(),draw_poly_to_resource()でテクスチャを利用しない場合にresourceにnullptrを指定出来ないのを修正
- \[auf2] FILTER_ITEM_COLOR_LISTを追加
- \[auf2] ANCHOR_SECTION,ANCHOR_HANDLEを仮追加
- \[auf2] サンプルフィルタプラグインを更新

## 2026/11/14

- \[aux2] EDIT_SECTIONにget_effect_handle(),get_effect_type_flag()を追加
- \[aux2] メニューを登録した場合に言語設定のプラグイン名のセクションを優先して参照するようにした
- プラグイン名を表示する場合に言語設定のプラグイン名のセクションを優先して参照するようにした
- ウィンドウクライアントのサンプルプラグインを更新

## 2026/11/7

- \[aux2] ウィンドウメニューにメニューを登録した場合に言語設定(Menu)が反映されないのを修正
- \[aux2] register_event_listener()のイベント種別にRELOAD_LANGUAGEを追加
- \[auf2] 設定名の一部のみを表示させる指定の説明の追加と対象に設定グループ項目とセパレーター項目を追加
- \[auf2] FILTER_ITEM_HIDE_RULEの非表示条件の条件項目を追加

## 2026/10/31

- \[auf2] FILTER_ITEM_HIDE_RULEの非表示条件の対象項目を追加
- \[auf2] FILTER_PROC_VIDEOにget_camera_mode(),get_camera_control_object()を追加
- \[auf2] OBJECT_INFOに幾つかのフラグを追加

## 2026/10/24

- \[aux2] register_font_collection()で登録したフォントの解放タイミングを調整
- \[auf2] get_framebuffer_texture2d()が正しく返却されないことがあるのを修正
- \[auf2] FILTER_PROC_AUDIOにget_audiobuffer_data(),set_audiobuffer_data()を追加
- \[aux2] EDIT_HANDLEにget_direct3d_device()を追加
- \[aux2] PROJECT_FILEに幾つかの関数を追加

## 2026/10/17

- \[aux2] get_mouse_layer_frame(),pos_to_layer_frame()がtrueとなる条件を実際のレイヤー編集領域のみとなるように修正
- \[aux2] set_object_item_value(),set_effect_item_value()で設定値が不正な場合にfalseが返却されるように修正
- \[aux2] get_palette_info()でPALETTE_INFOよりサイズが小さい場合に落ちるのを修正
- \[aux2] EDIT_HANDLEにget_high_dpi_ratio()を追加
- \[auf2] SCENE_INFOにflag,rendering_idを追加

## 2026/10/10

- \[auf2] get_output_image_param(),get_output_audio_param()の対象をnullptr指定した時に正しく取得出来ないことがあるのを修正
- \[aux2] ドラッグ操作等による編集中(Undo登録中)の状態でcall_edit_section()が失敗とならないのを修正
- \[aux2] EDIT_SECTIONにget_layer_color(),set_layer_color()を追加
- \[auf2] SCENE_INFOにorigin_idを追加

## 2026/9/27

- \[auf2] exec_effect()に自身以降のフィルタ効果を実行する指定を追加
- \[auf2] OBJECT_INFOにhandle,effect_handleを追加
- \[auf2] SCENE_INFOにidを追加

## 2026/9/19

- \[auf2] set_blend_mode_force(),get_group_control_object(),get_group_matrix()を追加
- \[auf2] FILTER_ITEM_BUTTONのコールバック関数の引数を追加
- \[auf2] FILTER_PLUGIN_TABLEにFLAG_HIDEMENUのフラグを追加
- \[aux2] EDIT_SECTIONにget_object_flag(),set_object_flag()を追加
- \[aux2] EDIT_SECTIONにget_object_id(),get_effect_id()を追加
- \[aux2] EDIT_HANDLEにenum_scene_name(),select_scene(),create_scene()を追加
- \[aux2] EDIT_HANDLEにcreate_project(),open_project_file(),save_project_file()を追加
- \[aux2] EDIT_HANDLEにoutput_file()を追加
- \[aux2] EDIT_INFOにbackgroundを追加
- \[aux2] register_event_listener()のイベント種別にCHANGE_EDIT_STATEを追加

## 2026/9/5

- \[auf2] FILTER_ITEM_HIDE_RULEの非表示条件の対象項目を追加

## 2026/8/31

- \[auf2] FILTER_PLUGIN_TABLEのitemsでFILTER_ITEM_HIDE_RULEより後の設定項目の値が正しく反映されないのを修正

## 2026/8/29

- \[aux2] move_object_section()で開始点,終了点を移動した時にレイヤー範囲が再描画されないのを修正
- \[aux2] 数値グループ項目の名称を対象として指定する関数が正しく動作しないのを修正
- \[auf2] FILTER_ITEM_HIDE_RULEを追加

## 2026/8/22

- \[auf2] set_filter_item_data_size()でデータサイズ変更した場合に正しくデータが保存されないのを修正
- \[aux2] 設定項目の名称で対象を指定する関数で設定値を持たない同名の項目があると正しく動作しないことがあるのを修正

## 2026/8/16

- \[aux2] delete_object()で削除したオブジェクトがget_selected_object()に含まれることがあるのを修正
- \[aux2] set_palette_info()の処理を改修して設定時に表示が更新されないことがあるのを修正
- \[aux2] get_effect_item_group_names()でグループ項目を指定出来るようにした
- \[aux2] enum_effect_item()で取得される設定項目種別を追加
- \[auf2] OBJECT_INFOにorigin_frameを追加
- \[cache2] CACHE_HANDLEにclear_image_cache(),clear_audio_cache()を追加

## 2026/8/8

- \[aux2] register_filter_plugin()で登録したFLAG_USERDATA利用のフィルタプラグインが正しく終了しないのを修正
- \[aux2] create_object_from_alias()の対象エイリアスのフレーム情報が1フレームの場合に正しく反映されないのを修正
- \[aux2] move_object_section()で開始点,終了点を移動できるようにした
- \[aux2] EDIT_SECTIONにマーク関連の関数を追加
- \[aux2] EDIT_SECTIONにset_palette_info()を追加
- \[aux2] EDIT_HANDLEにget_effect_item_group_names()を追加
- \[auf2] copy_image_resource()のコピー元に"layer","before"を追加
- \[auf2] release_image_resource(),exec_effect()を追加

## 2026/8/2

- \[auf2] OBJECT_INFOにeffect_layerを追加
- \[aux2] rendering_scene_video(),rendering_scene_audio()のコールバック処理のスレッドを変更
- \[aux2] EDIT_HANDLEにrendering_object_video(),rendering_object_audio()を追加
- \[aux2] EDIT_SECTIONにmove_effect(),get_effect_data_value(),set_effect_data_value(),set_edited_state()を追加
- \[auf2] FILTER_ITEM_DATAの排他制御を改善、説明を追記
- \[aux2] create_effect()の説明を追記

## 2026/7/25

- \[aux2] 選択オブジェクトをdelete_object()で削除した時に正しく選択解除されるように修正
- \[aux2] EDIT_SECTIONにcreate_effect(),delete_effect()を追加
- \[aux2] EDIT_SECTIONにcreate_object_section(),delete_object_section(),move_object_section()を追加
- \[auf2] set_filter_item_data_size()を追加してFILTER_ITEM_DATAのサイズを変更出来るようにした
- \[auf2] FLAG_USERDATA等を追加してエフェクトに任意のユーザーデータを関連付けれるようにした

## 2026/7/18

- \[aux2] set_focus_object()で削除されたオブジェクトが選択されないように修正
- \[aux2] set_focus_object()で選択するオブジェクトを解除出来るようにした

## 2026/7/12

- \[aux2] フィルタプラグインからget_layer_enable(),get_layer_lock(),get_layer_name()を利用した時の参照先シーンを修正
- \[aux2] set_object_item_value(),set_effect_item_value()でレイヤー範囲を変更した時にUndo出来ないのを修正
- \[aux2] register_event_listener()のイベント種別にCHANGE_FOCUS_OBJECTを追加
- ファイルパス変数の説明を追加

## 2026/7/5

- \[aux2] get_grid_bpm_list(),set_grid_bpm_list()の引数を変更

## 2026/7/4

- \[aux2] EDIT_SECTIONの文字列返却の仕組みを調整
- \[aux2] EDIT_SECTIONにget_grid_bpm_list(),set_grid_bpm_list()を追加
- \[aux2] EDIT_SECTIONにEFFECT_HANDLE関連の関数を追加
- \[mod2] get_param_type()を追加

## 2026/6/28

- \[auf2]\[aux2] get_font()をFILTER_PROC_VIDEOからEDIT_SECTIONに移動
- \[auf2] シーンの参照時にget_output_image_param(),get_output_audio_param()が正しく取得出来ないのを修正
- \[aux2] フィルタプラグインからfind_object(),get_object_track_value()を利用した時の参照先シーンを修正
- \[aux2] EDIT_SECTIONにget_object_track_group_namesを追加
- \[mod2] push_result_meta_table()の引数を変更,get_param_meta_table()を追加
- \[mod2] スクリプトモジュールのサンプルを更新

## 2026/6/20

- \[auf2] FILTER_PROC_VIDEOにget_font()を追加
- \[aux2] TRACK_INFOにgroup_num,group_indexを追加
- \[aui2]\[auo2] 汎用プラグインから登録した場合にfunc_config()のdll_hinstが設定されないのを修正

## 2026/6/14

- \[auf2] FILTER_ITEM_CHECK_SECTIONの引数を追加
- \[auf2] OBJECT_INFOにframe_s,frame_eを追加
- \[aux2] EDIT_HANDLEにenum_font_name(),enum_palette_name()を追加
- \[aux2] EDIT_SECTIONにget_palette_name(),get_palette_info()を追加
- \[aux2] HOST_APP_TABLEにregister_event_listener()を追加
- \[mod2] push_result_function(),push_result_meta_table()を追加

## 2026/6/7

- \[aux2] EDIT_SECTIONにオブジェクトの設定項目の情報取得関数を追加
- \[aux2] HOST_APP_TABLEにregister_font_collection()を追加

## 2026/5/30

- \[aux2] 汎用プラグインのUninitializePluginのタイミングを調整
- \[auf2] 画像と音声を両対応した時に設定値が正しく取得出来ないことがあるのを修正
- \[auf2] FILTER_PROC_VIDEOのシェーダー実行の関数名を変更
- \[auf2] FILTER_PROC_VIDEOに幾つかの関数を追加、引数の修飾子を調整
- \[aux2] EDIT_HANDLEに幾つかの関数を追加
- \[cache2] CACHE_HANDLEに幾つかの関数を追加

## 2026/5/24

- \[auf2] FILTER_ITEM_TRACKの引数名を修正

## 2026/5/24

- \[aux2] get_object_alias()が複数スレッドから同時に呼ばれた時に正しく取得出来ないのを修正
- \[aux2] EDIT_SECTIONの参照時の排他制御を調整
- \[aux2] 汎用プラグインのUninitializePluginのタイミングを調整
- \[auf2] FILTER_ITEM_CHECK_SECTION,FILTER_ITEM_TRACK_GROUPを追加
- \[auf2] FILTER_ITEM_TRACKの引数を追加
- \[auf2] FILTER_PROC_VIDEOに幾つかの関数を追加
- \[auf2] サンプルフィルタプラグインを更新

## 2026/5/17

- \[auf2] OBJECT_INFOにlayer,index,numを追加
- \[auf2] FILTER_PROC_VIDEO,FILTER_PROC_AUDIOに幾つかの関数を追加
- \[auf2]\[mod2]\[aux2] キャッシュ関連機能の関数定義(InitializeCache)を追加
- \[auf2]\[mod2] EDIT_SECTIONの参照用の関数を利用出来るようにした
- \[auf2] サンプルフィルタプラグインを更新

## 2026/5/10

- \[auo2] OUTPUT_PLUGIN_TABLEにプロジェクトファイル側に出力設定を保持する為のフラグや関数を追加
- \[aux2] 編集レジュームが有効でレジュームデータが無い時にregister_project_load_handler()が呼ばれないのを修正
- \[aux2] EDIT_SECTIONにget_layer_enable(),set_layer_enable(),get_layer_lock(),set_layer_lock()を追加
- \[aux2] EDIT_SECTIONにget_object_section_num(),get_focus_object_section()を追加
- \[aux2] HOST_APP_TABLEにregister_script_module_name()を追加
- \[aux2] レイヤーメニュー、オブジェクトメニュー、設定項目メニューの登録でメニューを階層にする指定を追加

## 2026/5/4

- \[aux2] HOST_APP_TABLEにregister_object_item_menu(),register_object_item_menu_param()を追加

## 2026/4/28

- \[aux2] call_edit_section()のコールバック関数をメインスレッドで呼ばれるように修正 ※色々問題があるので戻します
- \[aux2] enum_effect_name()のエフェクトフラグにEFFECT_FLAG_CAMERAを追加

## 2026/4/26

- \[aux2] call_edit_section()のコールバック関数を呼び出し元と同じスレッドで呼ばれるように修正
- \[aux2] enum_effect_name()のエフェクト種別にEFFECT_TYPE_CONTROL,EFFECT_TYPE_OUTPUTを追加
- \[aux2] EDIT_HANDLEにenum_effect_item()を追加

## 2026/4/18

- \[aux2] EDIT_HANDLEにcall_read_section,call_read_section_param()を追加

## 2026/4/12

- \[auf2] FILTER_ITEM_SEPARATORを追加
- \[aux2] EDIT_HANDLEにget_edit_state()を追加
- \[aux2] EDIT_SECTIONの幾つかの関数の実装を改善
- \[au2pkg] package.iniにuninstallSubFolderFileの項目を追加

## 2026/3/29

- \[mod2] push_result_array_boolean(),push_result_table_boolean()を追加

## 2026/3/14

- \[aux2] 引数に存在しないファイルを指定してアプリを起動した時にregister_project_load_handler()が呼ばれないのを修正
- \[aux2] set_object_item_value()でテキスト設定を変更した時にオブジェクト設定の表示が更新されないことがあるのを修正
- \[aux2] get_mouse_layer_frame()でファイルD&D時のドロップ位置を取得出来るようにした
- 各種ヘッダーファイルに#pragma onceを追加

## 2026/3/8

- \[aux2] set_object_item_value()で対象レイヤー数を変更した時にレイヤー編集の表示に反映されないのを修正
- \[aux2] HOST_APP_TABLEにregister_file_drop_handler(),register_file_drop_param_handler()を追加

## 2026/2/28

- \[aux2] 汎用プラグイン情報取得関数定義(GetCommonPluginTable)を追加
- \[au2pkg] package.iniにパッケージ情報の項目を追加

## 2026/2/23

- \[auf2] FILTER_ITEM_BUTTONのコールバック関数の呼び出し時に各設定項目の設定値を更新するように修正
- \[auo2] OUTPUT_PLUGIN_TABLEに静止画出力向けのフラグを追加
- \[aux2] EDIT_HANDLEをRegisterPlugin処理内から利用した時の説明を追加
- \[au2pkg] パッケージファイルにパッケージ情報を記述したiniファイルを含められるようにした

## 2026/2/14

- \[aux2] get_edit_info()の処理時に同一スレッドが更新ロック状態でも取得出来るようにした
- \[aux2] レイヤー名、シーン名の取得・設定関数を追加
- \[aux2] シーン情報の設定関数を追加
- \[aui2]\[auo2]\[auf2]\[mod2]\[aux2] 必要な本体バージョン番号の関数定義(RequiredVersion)を追加

## 2026/2/8

- \[auf2] OBJECT_INFOのidの値を描画対象のオブジェクトIDとなるように修正
- \[aux2] メインスレッドからcall_edit_section()を呼び出した時は直接処理するように修正
- \[aux2] EDIT_HANDLEにget_host_app_window()を追加
- \[aux2] HOST_APP_TABLEにEDIT_SECTIONにしないメニュー登録関数を追加
- \[au2pkg] 同名のパッケージファイルが既にインストールされている場合は削除後にインストールするようにした

## 2026/2/1

- \[config2] get_color_code()で複数色定義の項目取得で例外になるのを修正
- \[config2] CONFIG_HANDLEにget_color_code_index()を追加
- \[au2pkg] パッケージファイルにインストール対象外のファイルを含められるようにした
- \[au2pkg] パッケージのインストール時のダイアログに表示するテキストファイルを含められるようにした

## 2026/1/25

- \[aui2]\[auo2]\[auf2]\[mod2]\[aux2] 設定関連機能の関数定義(InitializeConfig)を追加
- \[aux2] EDIT_HANDLEにenum_module_info()を追加
- ログ出力機能の文字制限をLOG_HANDLEのコメントに追記
- プラグインの配置場所をPluginフォルダの一つ下のフォルダも対象とするようにした
- プラグイン・スクリプト等を纏めてインストールするパッケージファイルの説明を追加

## 2026/1/12

- \[auf2] FILTER_ITEM_FOLDERを追加

## 2026/1/11

- \[aux2] EDIT_HANDLEにrestart_host_app(),enum_effect_name()を追加
- \[auf2] FILTER_ITEM_STRING,FILTER_ITEM_TEXTを追加
- \[auf2] サンプルのフィルタプラグインに対応する言語ファイルを追加

## 2025/12/27

- \[aux2] アプリ起動時のプロジェクト初期化時にregister_project_load_handler()が呼ばれないことがあるのを修正
- \[aux2] register_input_plugin()で登録した対応ファイルの拡張子の関連付けが反映されないのを修正
- \[aux2] HOST_APP_TABLEにregister_change_scene_handlerを追加
- \[aux2] EDIT_INFOにscene_idを追加
- \[auf2] FILTER_ITEM_BUTTONを追加
- \[auf2] OBJECT_INFOにフィルタオブジェクトかのフラグを追加

## 2025/12/20

- \[aux2] get_object_item_value(),set_object_item_value()が正しく取得反映されないことがあるのを修正
- \[aux2] HOST_APP_TABLEにregister_edit_menu(),register_clear_cache_handler()を追加

## 2025/12/14

- \[aux2] set_cursor_layer_frame()が正しく反映されないことがあるのを修正
- \[auf2] FILTER_PLUGIN_TABLEにフィルタオブジェクトのサポートフラグを追加

## 2025/12/7

- \[aux2] EDIT_INFOにレイヤー編集関連の情報を追加
- \[aux2] EDIT_SECTIONにset_display_layer_frame(),set_select_range(),set_grid_bpm()を追加
- \[aux2] EDIT_SECTIONにget_object_name(),set_object_name()を追加

## 2025/12/6

- \[aux2] EDIT_SECTIONにset_cursor_layer_frame()を追加
- \[aux2] HOST_APP_TABLEにregister_config_menu()を追加
- \[aux2] create_object_from_alias()で複数オブジェクトのエイリアスデータを利用出来るようにした

## 2025/12/2

- \[aux2] EDIT_HANDLEにget_edit_info()を追加
- \[aux2] EDIT_SECTIONにget_mouse_layer_frame(),pos_to_layer_frame()を追加
- \[aux2] EDIT_SECTIONにis_support_media_file(),get_media_info()を追加
- \[aux2] EDIT_SECTIONにcreate_object_from_media_file(),create_object()を追加
- \[aux2] EDIT_SECTIONにget_project_file()を追加
- \[aux2] PROJECT_FILEにget_project_file_path()を追加
- \[auf2] FILTER_ITEM_GROUPにグループの終端の設定方法を追加

## 2025/11/30

- \[auf2] FILTER_ITEM_GROUPを追加
- \[aux2] 登録したオブジェクトメニューが表示されないことがあるのを修正

## 2025/11/22

- \[auf2] FILTER_PROC_VIDEOにget_image_texture2d(),get_framebuffer_texture2d()を追加
- \[aux2] EDIT_SECTIONにcount_object_effect()を追加
- \[aux2] EDIT_HANDLEにcall_edit_section_param()を追加
- \[auf2] メディアオブジェクトのサンプルフィルタを更新
- \[aux2] ウィンドウクライアントのサンプルプラグインを更新

## 2025/11/9

- \[mod2] get_param_table_boolean()を追加

## 2025/11/8

- \[aui2]\[auo2]\[auf2]\[mod2]\[aux2] ログ出力機能の関数定義(InitializeLogger)を追加
- \[auf2] FILTER_ITEM_DATAを追加
- \[aux2] HOST_APP_TABLEにregister_layer_menu(),register_object_menu()を追加
- \[aux2] EDIT_SECTIONにget_selected_object(),get_selected_object_num()を追加

## 2025/11/2

- \[aux2] get_object_item_value(),set_object_item_value()のエフェクト指定方法を追加
- \[aux2] EDIT_SECTIONにoutput_log()を追加
- \[auf2] OBJECT_INFOにeffect_idを追加

## 2025/11/1

- \[aux2] プロジェクトファイルの独自データ保存向けの関数を追加
- \[aux2] プロジェクトデータ編集向けの関数を追加

## 2025/10/26

- \[mod2] get_param_boolean(),push_result_boolean()を追加
- \[aux2] 独自ウィンドウを追加する汎用プラグインのサンプルを追加

## 2025/10/12

- \[mod2] スクリプトモジュールのサンプルを追加

## 2025/10/5

- \[aui2]\[auo2] DLL初期化終了時の関数定義(InitializePlugin,UninitializePlugin)を追加
- \[auf2] フィルタプラグインのサンプルを追加

## 2025/8/16

- \[aui2] マルチトラック対応用の関数(func_set_track)を追加
- \[aui2] 時間指定読み込み対応用の関数(func_time_to_frame)を追加

## 2025/7/20

- \[auo2] 対応フォーマットにPA64,HF64,YC48を追加
- \[aui2] 対応フォーマットにPA64,HF64,YC48を追加
- \[aui2] 拡張用の予約項目を追加

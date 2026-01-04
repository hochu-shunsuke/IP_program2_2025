
//--------------------------------------------------------------------
//
//	サンプル１　画像ファイルを読み込んで表示するプログラム
//		目的：　ファイルの読み込み方法と表示方法を学ぶ
//		課題１：　ファイル名を変えて表示を確認する．
//		課題２：　ウィンドウの名前を"Image"から別の名前に変えてみる．
//
//--------------------------------------------------------------------

#include "stdafx.h"
// stdafx.h にOpenCVのおまじないを追記している


int main(int argc, char* argv[])
{
	char		*source_file;	// 読み込むファイルの名前へのポインタ
	IplImage	*source_image;	// 読み込んだファイルへのポインタ

	// 読み込むファイルを指定する
	source_file = "../../sample_image/card000.JPG";

	// ファイルを読み込む
	source_image = cvLoadImage(source_file, CV_LOAD_IMAGE_COLOR);
		// １つ目のパラメータ：	ファイル名を指定する
		//						拡張子でファイルの形式を見分けるので，形式を指定する必要は無い．
		// ２つ目のパラメータ：	CV_LOAD_IMAGE_COLOR だとRGBカラー画像として読み込む
		//						CV_LOAD_IMAGE_GRAYSCALEだと濃淡画像として読み込む

	if (source_image == NULL){
		printf("ファイル %s を開くことができません．\n", source_file);
		return 1;
	}

	// ウィンドウを作成する
	cvNamedWindow("Hochu Shunsuke", CV_WINDOW_AUTOSIZE);
		//　１つ目のパラメータ：ウィンドウの名前を指定する．書き出すときにこの名前を使う．

	// 画像を表示する
	cvShowImage("Hochu Shunsuke", source_image);

	// キーが押されるまで待つ．
	cvWaitKey(0);
		//　パラメータで待つ時間を[msec]単位で指定する．0の場合はキーが押されるまで待ち続ける．

	// ウィンドウを開放する
	cvDestroyWindow("Hochu Shunsuke");

	// 画像の領域を開放する
	cvReleaseImage(&source_image);

	return 0;
}


//--------------------------------------------------------------------
//
//	サンプル６　色抽出
//		目的：　OpenCVでの画素の値の操作方法を学ぶ．
//		課題：　指定した範囲の色の画素だけを取り出すプログラムを完成させる．
//
//--------------------------------------------------------------------

#include "stdafx.h"
// stdafx.h にOpenCVのおまじないを追記している


int main(int argc, char* argv[])
{
	char		*source_file;	// 読み込むファイルの名前へのポインタ
	IplImage	*source_image;	// 読み込んだファイルへのポインタ

	// カラー画像を読み込む
	source_file = "../../sample_image/color_palette.png";
	source_image = cvLoadImage(source_file, CV_LOAD_IMAGE_COLOR);
	if (source_image == NULL){
		printf("ファイル %s を開くことができません．\n", source_file);
		return 1;
	}

	// ソース用のウィンドウを作成する
	cvNamedWindow("SourceImage", CV_WINDOW_AUTOSIZE);
		//　１つ目のパラメータ：　ウィンドウの名前を指定する．書き出すときにこの名前を使う．

	// ソースの画像を表示する
	cvShowImage("SourceImage", source_image);

	// キーが押されるまで待つ．
	cvWaitKey(0);

	// 結果を保存するために，入力画像と同じ大きさのカラー画像を確保する
	IplImage*	result_image = cvCreateImage(cvGetSize(source_image), IPL_DEPTH_8U, 3);

	// ソース画像から指定した色の画素だけを取り出す
	int  ix, iy;			// ループ変数
	int  pixel;				// 画素の番号 
	unsigned char r, g, b;  // 画素の値
	for (iy = 0; iy < source_image->height; iy++) {			// 画像の縦方向のループ
		for (ix = 0; ix < source_image->width; ix++) {		// 画像の横方向のループ
			pixel = iy*(source_image->widthStep) + ix * 3;	// １画素は3バイト
			b = source_image->imageData[pixel];
			g = source_image->imageData[pixel + 1];			// 画素の並びはB, G, R
			r = source_image->imageData[pixel + 2];			// （アルファベット順）


			// ここで指定された処理を行う
			// --- ここから下をレポートに張り付ける ---
			if (g < 200) {
				g = b = r = 0;
			}
			// --- ここまでをレポートに張り付ける ---


			// 結果を画像に保存する
			result_image->imageData[pixel] = b;
			result_image->imageData[pixel + 1] = g;			// 結果を画像に保存する
			result_image->imageData[pixel + 2] = r;
		}
	}

	// 結果をファイルに保存する
	// （ここに関数を記入する）

	// 結果を表示するためのウインドを定義する
	// （ここに関数を記入する）

	// 結果を上で定義したウインドに画像を表示する
	// （ここに関数を記入する）

	// キーが押されるまで待つ．
	cvWaitKey(0);
		//　パラメータで待つ時間を[msec]単位で指定する．0の場合はキーが押されるまで待ち続ける．

	// ウィンドウを開放する
	cvDestroyWindow("SourceImage");

	// 画像の領域を開放する
	cvReleaseImage(&source_image);

	return 0;
}

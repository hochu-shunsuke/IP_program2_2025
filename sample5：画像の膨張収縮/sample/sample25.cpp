
//--------------------------------------------------------------------
//
//	サンプル５　二値画像の膨張収縮のプログラム
//		目的１：　膨張処理による小さい穴を埋める処理を体験する
//		目的２：　収縮処理による小領域除去を体験する
//		課題１：　膨張の回数を変えて小穴除去結果の違いを比較する．
//		課題２：　収縮の回数を変えて小領域除去結果の違いを比較する．
//		課題３：　膨張と収縮を組み合わせて結果の違いを比較する．
//
//--------------------------------------------------------------------

#include "stdafx.h"
// stdafx.h にOpenCVのおまじないを追記している


int main(int argc, char* argv[])
{
	// 二値化したファイルを読み込む
	char*   source_file = "../../sample_image/binary1.jpg";
	IplImage*  source_image = cvLoadImage(source_file, CV_LOAD_IMAGE_GRAYSCALE);
	if (source_image == NULL){
		printf("ファイル %s を開くことができません．\n", source_file);   return 1;
	}

	// ウィンドウを作成する
	cvNamedWindow("Image", CV_WINDOW_AUTOSIZE);

	// 画像を表示する
	cvShowImage("Image", source_image);

	// キーが押されるまで待つ．
	cvWaitKey(0);

	// 結果を保存するために，入力画像と同じ大きさの濃淡画像を確保する
	IplImage*	destination_image = cvCreateImage(cvGetSize(source_image), IPL_DEPTH_8U, 1);
	IplImage*	temp_image;

	// 膨張処理する
	cvDilate(source_image, destination_image, 0, 1);
		// １番目の引数：　元の画像
		// ２番目の引数：　処理後の画像
		// ３番目の引数：　CreateStructuringElementExで定義される畳み込みのカーネル
		//					ここがNULLだと，値が非０の画素をそれを中心とする３×３の領域に拡大する
		// ４番目の引数：　繰り返しの回数

	// 元画像と結果画像を入れ替える
//	temp_image = destination_image; destination_image = source_image; source_image = temp_image;

	// 収縮処理する
//	cvErode(source_image, destination_image, NULL, 2);
		// １番目の引数：　元の画像
		// ２番目の引数：　処理後の画像
		// ３番目の引数：　CreateStructuringElementExで定義される畳み込みのカーネル
		//					ここがNULLだと，値が非０の画素をそれを中心とする３×３の領域に拡大する
		// ４番目の引数：　繰り返しの回数

	// 結果を表示する
	cvShowImage("Image", destination_image);

	// 画像を保存する
	cvSaveImage("destination_image.png", destination_image);

	// キーが押されるまで待つ．
	cvWaitKey(0);

	// ウィンドウを開放する
	cvDestroyWindow("Image");

	// 画像の領域を開放する
	cvReleaseImage(&source_image);
	cvReleaseImage(&destination_image);

	return 0;
}

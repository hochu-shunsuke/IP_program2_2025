
//--------------------------------------------------------------------
//
//	サンプル４　画像を二値化するプログラム
//		目的１：　カラー画像を濃淡画像に変換する方法を学ぶ
//		目的２：　画像の二値化方法を学ぶ
//		課題１：　閾値の値を変えて，結果を比較する．
//		課題２：　閾値以上の画素だけを取り出す．
//
//--------------------------------------------------------------------

#include "stdafx.h"
// stdafx.h にOpenCVのおまじないを追記している


int main(int argc, char* argv[])
{
	// ファイルを読み込む
	char*   source_file = "../../sample_image/sakura1s.jpg";
	IplImage*  source_image = cvLoadImage(source_file, CV_LOAD_IMAGE_COLOR);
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
	IplImage*	grayscale_image = cvCreateImage(cvGetSize(source_image), IPL_DEPTH_8U, 1);
	IplImage*	binary_image = cvCreateImage(cvGetSize(source_image), IPL_DEPTH_8U, 1);
		// １番目の引数：　入力画像の大きさを指定する．
		//					cvGetSize() は引数の画像の大きさを返す関数なので，入力画像と同じ大きさになる
		// ２番目の引数：　１プレーン（濃淡，赤，青，緑）のビット数．
		// ３番目の引数：　プレーンの数．濃淡画像なので1にする．

	// 濃淡画像に変換する
	cvCvtColor(source_image, grayscale_image, CV_BGR2GRAY);

	// 濃淡画像を表示する
	cvShowImage("Image", grayscale_image);

	// 濃淡画像を保存する
	cvSaveImage("grayscale_image.jpg", grayscale_image);

	// キーが押されるまで待つ．
	cvWaitKey(0);

	// 二値化の閾値を設定する
	int	threshold = 128;

	// 入力画像を二値化する
	cvThreshold(grayscale_image, binary_image, threshold, 255, CV_THRESH_BINARY);
		// １番目の引数：　元の画像
		// ２番目の引数：　二値化した画像
		// ３番目の引数：　二値化の閾値threshold
		// ４番目の引数：　閾値を超えた画素がとる値maxValue（超えない画素の値は0となる）
		// ５番目の引数：　二値化の方法．CV_THRESH_BINARY とすると，　
		//					閾値を超えたらmaxValue．そうでなければ0となる．

	// 画素数を数え，表示する
	int	ix, iy;				// ループ変数
	int	pixel;				// 画素のアドレス
	unsigned char value;	// 画素の値
	int	num0 = 0;			// ゼロの画素数
	int	num1 = 0;			// 非零の画素数
	for (iy = 0; iy < (*binary_image).height; iy++) {
		for (ix = 0; ix < (*binary_image).width; ix++) {
			pixel = iy*(*binary_image).widthStep + ix;
			value = (*binary_image).imageData[pixel];
			if (value == 0) num0++; else num1++;
		}
	}
	printf("閾値 = %d, 値がゼロの画素 = %d, 値が非ゼロの画素 = %d\n", threshold, num0, num1);

	// 二値化した画像を表示する
	cvShowImage("Image", binary_image);

	// 二値化した画像を保存する
	cvSaveImage("binary_image.jpg", binary_image);

	// キーが押されるまで待つ．
	cvWaitKey(0);

	// ウィンドウを開放する
	cvDestroyWindow("Image");

	// 画像の領域を開放する
	cvReleaseImage(&source_image);
	cvReleaseImage(&grayscale_image);
	cvReleaseImage(&binary_image);

	return 0;
}

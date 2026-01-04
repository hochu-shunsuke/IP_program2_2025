//--------------------------------------------------------------------
//
//	課題2-2c：リサイズ時における補間方法の違いを確認する
//  1. 最近隣接補間で20%に縮小
//  2. 縮小画像を3つの補間方法で5倍に拡大（元のサイズに戻す）
//
//--------------------------------------------------------------------
#include "stdafx.h"
// stdafx.h にOpenCVのおまじないを追記している

int main(int argc, char* argv[])
{
	// ====== ステップ1：元画像を読み込む ======
	char* source_file = "../../sample_image/photo095.jpg";
	IplImage* source_image = cvLoadImage(source_file, CV_LOAD_IMAGE_COLOR);
	if (source_image == NULL) {
		printf("ファイル %s を開くことができません．\n", source_file);
		return 1;
	}

	// ウィンドウを作成する
	cvNamedWindow("Image", CV_WINDOW_AUTOSIZE);

	// 元画像を表示する
	printf("元画像サイズ: %d x %d\n", (*source_image).width, (*source_image).height);
	cvShowImage("Image", source_image);
	cvWaitKey(0);

	// ====== ステップ2：20%に縮小する（最近隣接補間） ======
	double	shrink_scale = 0.2;  // 20%に縮小

	// 縮小後の画像サイズを設定する
	CvSize	shrink_size;
	shrink_size.height = (int)((*source_image).height * shrink_scale);
	shrink_size.width = (int)((*source_image).width * shrink_scale);

	// 縮小画像用の領域を確保する
	IplImage* shrink_image;
	shrink_image = cvCreateImage(shrink_size, (*source_image).depth, (*source_image).nChannels);

	// 最近隣接補間で縮小する
	cvResize(source_image, shrink_image, CV_INTER_NN);

	// 縮小画像を表示・保存する
	printf("縮小画像サイズ: %d x %d\n", (*shrink_image).width, (*shrink_image).height);
	cvShowImage("Image", shrink_image);
	cvSaveImage("photo095-shrink.jpg", shrink_image);  // 一時保存
	cvWaitKey(0);

	// ====== ステップ3：元のサイズに合わせて拡大用サイズを設定 ======
	double	expand_scale = 5.0;  // 5倍に拡大（20% → 100%に戻す）

	// 拡大後の画像サイズを設定する（元画像と同じサイズ）
	CvSize	expand_size;
	expand_size.height = (int)((*shrink_image).height * expand_scale);
	expand_size.width = (int)((*shrink_image).width * expand_scale);

	printf("拡大後サイズ: %d x %d\n", expand_size.width, expand_size.height);

	// ====== ステップ4：3つの補間方法で拡大する ======

	// 【1】最近隣接補間で拡大
	IplImage* expand_nn;
	expand_nn = cvCreateImage(expand_size, (*shrink_image).depth, (*shrink_image).nChannels);
	cvResize(shrink_image, expand_nn, CV_INTER_NN);
	cvShowImage("Image", expand_nn);
	cvSaveImage("photo095-nn.jpg", expand_nn);
	printf("最近隣接補間で保存: photo095-nn.jpg\n");
	cvWaitKey(0);

	// 【2】バイリニア補間で拡大
	IplImage* expand_linear;
	expand_linear = cvCreateImage(expand_size, (*shrink_image).depth, (*shrink_image).nChannels);
	cvResize(shrink_image, expand_linear, CV_INTER_LINEAR);
	cvShowImage("Image", expand_linear);
	cvSaveImage("photo095-linear.jpg", expand_linear);
	printf("バイリニア補間で保存: photo095-linear.jpg\n");
	cvWaitKey(0);

	// 【3】バイキュービック補間で拡大
	IplImage* expand_cubic;
	expand_cubic = cvCreateImage(expand_size, (*shrink_image).depth, (*shrink_image).nChannels);
	cvResize(shrink_image, expand_cubic, CV_INTER_CUBIC);
	cvShowImage("Image", expand_cubic);
	cvSaveImage("photo095-cubic.jpg", expand_cubic);
	printf("バイキュービック補間で保存: photo095-cubic.jpg\n");
	cvWaitKey(0);

	// ====== メモリ解放 ======
	cvDestroyWindow("Image");
	cvReleaseImage(&source_image);
	cvReleaseImage(&shrink_image);
	cvReleaseImage(&expand_nn);
	cvReleaseImage(&expand_linear);
	cvReleaseImage(&expand_cubic);

	printf("処理完了\n");
	return 0;
}


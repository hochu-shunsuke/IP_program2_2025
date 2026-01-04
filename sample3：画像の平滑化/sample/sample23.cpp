//--------------------------------------------------------------------
//
//  課題2-3a：画像の平滑化 - フィルタサイズを変えて比較
//      目的：　平滑化する範囲を変えて違いを確認する
//      方法：　フィルタサイズを3×3, 5×5, 7×7, 9×9に変えて
//              単純平均（CV_BLUR）で平滑化する
//      画像：　photo095.jpg
//
//--------------------------------------------------------------------


#include "stdafx.h"
// stdafx.h にOpenCVのおまじないを追記している




int main(int argc, char* argv[])
{
   // ファイルを読み込む（photo095.jpgを使用）
   char*   source_file = "../../sample_image/photo095.jpg";
   IplImage*  source_image = cvLoadImage(source_file, CV_LOAD_IMAGE_COLOR);
   if (source_image == NULL){
       printf("ファイル %s を開くことができません．\n", source_file);   return 1;
   }
   printf("画像 %s を読み込みました．\n", source_file);


   // ウィンドウを作成する
   cvNamedWindow("Original", CV_WINDOW_AUTOSIZE);
   cvNamedWindow("Smoothed", CV_WINDOW_AUTOSIZE);


   // 元画像を表示する
   cvShowImage("Original", source_image);
   printf("元画像を表示しました．キーを押すと平滑化を開始します．\n");
   cvWaitKey(0);


   // 結果を保存するために，入力画像と同じ大きさの画像領域を確保する
   IplImage*   smooth_image = cvCreateImage(cvGetSize(source_image), IPL_DEPTH_8U, 3);
       // １番目の引数：　入力画像の大きさを指定する．
       //              cvGetSize() は引数の画像の大きさを返す関数なので，入力画像と同じ大きさになる
       // ２番目の引数：　１プレーン（濃淡，赤，青，緑）のビット数．
       // ３番目の引数：　プレーンの数
       //              上では，R,G,B各8ビットの画像領域を確保することになる．




   //====================================================================
   // 課題2-3a: 4種類のフィルタサイズで平滑化を実行
   //====================================================================


   // --- フィルタサイズ 3×3 ---
   cvSmooth(source_image, smooth_image, CV_BLUR, 3, 3);
       // CV_BLUR：単純平滑化（単純平均）
       // 4番目の引数：X方向の画素数（3）
       // 5番目の引数：Y方向の画素数（3）
   cvShowImage("Smoothed", smooth_image);
   printf("フィルタサイズ 3×3 で平滑化しました．\n");
   cvSaveImage("photo095-f3.png", smooth_image);
   printf("画像を photo095-f3.png として保存しました．\n");
   cvWaitKey(0);


   // --- フィルタサイズ 5×5 ---
   cvSmooth(source_image, smooth_image, CV_BLUR, 5, 5);
   cvShowImage("Smoothed", smooth_image);
   printf("フィルタサイズ 5×5 で平滑化しました．\n");
   cvSaveImage("photo095-f5.png", smooth_image);
   printf("画像を photo095-f5.png として保存しました．\n");
   cvWaitKey(0);


   // --- フィルタサイズ 7×7 ---
   cvSmooth(source_image, smooth_image, CV_BLUR, 7, 7);
   cvShowImage("Smoothed", smooth_image);
   printf("フィルタサイズ 7×7 で平滑化しました．\n");
   cvSaveImage("photo095-f7.png", smooth_image);
   printf("画像を photo095-f7.png として保存しました．\n");
   cvWaitKey(0);


   // --- フィルタサイズ 9×9 ---
   cvSmooth(source_image, smooth_image, CV_BLUR, 9, 9);
   cvShowImage("Smoothed", smooth_image);
   printf("フィルタサイズ 9×9 で平滑化しました．\n");
   cvSaveImage("photo095-f9.png", smooth_image);
   printf("画像を photo095-f9.png として保存しました．\n");
   cvWaitKey(0);


   //====================================================================
   // 完了メッセージ
   //====================================================================
   printf("\n======================================\n");
   printf("全てのフィルタサイズでの平滑化が完了しました．\n");
   printf("保存されたファイル：\n");
   printf("  - photo095-f3.png (3×3フィルタ)\n");
   printf("  - photo095-f5.png (5×5フィルタ)\n");
   printf("  - photo095-f7.png (7×7フィルタ)\n");
   printf("  - photo095-f9.png (9×9フィルタ)\n");
   printf("======================================\n");


   // ウィンドウを開放する
   cvDestroyWindow("Original");
   cvDestroyWindow("Smoothed");


   // 画像の領域を開放する
   cvReleaseImage(&source_image);
   cvReleaseImage(&smooth_image);


   return 0;
}





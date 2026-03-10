#ifndef BKECORE_H
#define BKECORE_H

#include <opencv2/core/cuda.hpp>


namespace bkecore
{
    #define BLOCK_ROWS 16
    #define BLOCK_COLS 16

    void bke_labeling(const cv::cuda::GpuMat& img,cv::cuda::GpuMat& labels);
}

#endif

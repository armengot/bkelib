#ifndef BKEAPI_H
#define BKEAPI_H

/* external standard */
#include <opencv2/core.hpp>
#include <opencv2/core/cuda.hpp>

class bkeapi
{
    private:
        cv::cuda::GpuMat image;        
        cv::cuda::GpuMat labels;
        int ncols = 0;
        int nrows = 0;

    public:
        bkeapi();
        ~bkeapi();

        void img(const cv::cuda::GpuMat& input);
        cv::cuda::GpuMat getlabels();
        std::vector<cv::Rect> getboxes();
        void reset();
};

#endif

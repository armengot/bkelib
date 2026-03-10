# Block-based Komura Equivalence

This Connected Components Labeling (CCL) algorithm was shown as a GPU optimization solution introducing a block-based approach in the paper referenced:

S. Allegretti, F. Bolelli and C. Grana, "*Optimized Block-Based Algorithms to Label Connected Components on GPUs*" in IEEE Transactions on Parallel and Distributed Systems, vol. 31, no. 2, pp. 423-438, 1 Feb. 2020, doi: 10.1109/TPDS.2019.2934683.

* URL: https://ieeexplore.ieee.org/document/8798895

<img src="https://img.shields.io/badge/cuda-60%25-red">&nbsp;<img src="https://img.shields.io/badge/C%2FC%2B%2B-80%25-green">&nbsp;<img src="https://img.shields.io/badge/CMakelists.txt-tested-blue">&nbsp;<img src="https://img.shields.io/badge/Ubuntu-20.4-pink">&nbsp;

![original](doc/allegretti.png)

## API

Just like done in the [buflib](https://github.com/armengot/buflib) repo, the CCL/BKE algorithm is tested here to obtain connected components at record speed, processed on the GPU.

The code downloaded from the [YACCLAB](https://github.com/prittt/YACCLAB) repo is placed here in the **bufcore.cu** file (copied&pasted), and a C++ wrapper class has been added, to which I have incorporated the extraction of bounding boxes.

![marv](doc/marv_test.png)

## Usage

As simple as seen before:

```
cv::cuda::GpuMat img,glabels;
cv::Mat labels;
bkeapi b;

// BKE api usage
b.img(img);    
glabels = b.getlabels();    
glabels.download(labels);    

// getting bounding boxes
std::vector<cv::Rect> boxes = b.getboxes();
```

## Times

GOAL: The whole 4k (RGB) image must be processed in less than 33.33ms if the total video rate must be around 30FPS.

Allegretti et al. provide us with an algorithm to obtain the labeled image in the range of 0–1 ms; my added layer for extracting the bounding boxes is not as efficient, but overall it does not exceed the required maximum.

```
[BKE] processing image [2880x2160] with ../sample/sample0.jpg took 3.216 milliseconds.
[API] getting boxes    [2880x2160] with ../sample/sample0.jpg took 445.978 milliseconds. TOTAL: 449.194
[BKE] processing image [2880x2160] with ../sample/sample1.jpg took 0.349 milliseconds.
[API] getting boxes    [2880x2160] with ../sample/sample1.jpg took 3.311 milliseconds. TOTAL: 3.66
[BKE] processing image [2880x2160] with ../sample/sample2.jpg took 0.415 milliseconds.
[API] getting boxes    [2880x2160] with ../sample/sample2.jpg took 3.307 milliseconds. TOTAL: 3.722
[BKE] processing image [2880x2160] with ../sample/sample3.jpg took 0.327 milliseconds.
[API] getting boxes    [2880x2160] with ../sample/sample3.jpg took 3.295 milliseconds. TOTAL: 3.622
[BKE] processing image [2880x2160] with ../sample/sample4.jpg took 0.41 milliseconds.
[API] getting boxes    [2880x2160] with ../sample/sample4.jpg took 3.377 milliseconds. TOTAL: 3.787
[BKE] processing image [2880x2160] with ../sample/sample5.jpg took 0.326 milliseconds.
[API] getting boxes    [2880x2160] with ../sample/sample5.jpg took 3.285 milliseconds. TOTAL: 3.611
[BKE] processing image [2880x2160] with ../sample/sample6.jpg took 0.325 milliseconds.
[API] getting boxes    [2880x2160] with ../sample/sample6.jpg took 3.218 milliseconds. TOTAL: 3.543
[BKE] processing image [2880x2160] with ../sample/sample7.jpg took 0.311 milliseconds.
[API] getting boxes    [2880x2160] with ../sample/sample7.jpg took 3.15 milliseconds. TOTAL: 3.461
[BKE] processing image [2880x2160] with ../sample/sample8.jpg took 0.468 milliseconds.
[API] getting boxes    [2880x2160] with ../sample/sample8.jpg took 3.739 milliseconds. TOTAL: 4.207
[BKE] processing image [2880x2160] with ../sample/sample9.jpg took 0.317 milliseconds.
[API] getting boxes    [2880x2160] with ../sample/sample9.jpg took 3.042 milliseconds. TOTAL: 3.359

```
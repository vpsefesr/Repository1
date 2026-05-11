#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "lodepng.h"

// принимаем на вход: имя файла, указатели на int для хранения прочитанной ширины и высоты картинки
// возвращаем указатель на выделенную память для хранения картинки
// Если память выделить не смогли, отдаем нулевой указатель и пишем сообщение об ошибке
unsigned char* load_png(const char* filename, unsigned int* width, unsigned int* height)
{
    unsigned char* image = NULL;
    int error = lodepng_decode32_file(&image, width, height, filename);
    if (error != 0) {
        printf("error %u: %s\n", error, lodepng_error_text(error));
    }
    return (image);
}

// принимаем на вход: имя файла для записи, указатель на массив пикселей,  ширину и высоту картинки
// Если преобразовать массив в картинку или сохранить не смогли,  пишем сообщение об ошибке
void write_png(const char* filename, const unsigned char* image, unsigned width, unsigned height)
{
    unsigned char* png;
    long unsigned int pngsize;
    int error = lodepng_encode32(&png, &pngsize, image, width, height);
    if (error == 0) {
        lodepng_save_file(png, pngsize, filename);
    }
    else {
        printf("error %u: %s\n", error, lodepng_error_text(error));
    }
    free(png);
}

// контраст: светлые - светлее, темные - темнее
void contrast(unsigned char* col, int bw_size)
{
    int i;
    for (i = 0; i < bw_size; i++)
    {
        if (col[i] < 100) //55
            col[i] = 0;
        if (col[i] > 99) //195
            col[i] = 255;
    }
    return;
}

// Гауссово размыттие
void Gauss_blur(unsigned char* col, unsigned char* blr_pic, int width, int height)
{
    int i, j;
    for (i = 1; i < height - 1; i++)
        for (j = 1; j < width - 1; j++)
        {
            blr_pic[width * i + j] = 0.084 * col[width * i + j] + 0.084 * col[width * (i + 1) + j] + 0.084 * col[width * (i - 1) + j];
            blr_pic[width * i + j] = blr_pic[width * i + j] + 0.084 * col[width * i + (j + 1)] + 0.084 * col[width * i + (j - 1)];
            blr_pic[width * i + j] = blr_pic[width * i + j] + 0.063 * col[width * (i + 1) + (j + 1)] + 0.063 * col[width * (i + 1) + (j - 1)];
            blr_pic[width * i + j] = blr_pic[width * i + j] + 0.063 * col[width * (i - 1) + (j + 1)] + 0.063 * col[width * (i - 1) + (j - 1)];
        }
    return;
}

// однокомпонентный массив из серых пикселей
void blackAndWhite(unsigned char* colorPic, unsigned char* resPic, int size)
{
    for (int i = 0; i < size; i++)
    {
        int sum = 0;
        for (int j = 0; j < 3; j++)
        {
            sum += colorPic[i * 4 + j];
        }
        resPic[i] = sum / 3;
    }
    return;
}

// перевод 1-компонентного массива в 4-компонентный
void convert(unsigned char* pic, unsigned char* resPic, int size)
{
    for (int i = 0; i < size; i++)
    {
        for (int j = 0; j < 3; j++)
            resPic[4 * i + j] = pic[i];
        resPic[4 * i + 3] = 255;
    }
    return;
}

struct Stack
{
    int* data;
    int size;
};

struct Stack stack;

void DFS(int* visited, unsigned char* pic, int width, int height, int cur, int* count) {
    stack.size = 1;     // очистка стека + положили 1 пиксель
    stack.data[0] = cur;    // кладем первый пиксель
    visited[cur] = 1;

    while (stack.size > 0)
    {
        cur = stack.data[--stack.size]; // уменьшаем размер стека и берем верхний элемент

        if (pic[cur] == 255) {
            *count = *count + 1;
        }

        if (cur % width > 0)
            if (visited[cur - 1] == 0 && pic[cur - 1] == 255) {
                stack.data[stack.size++] = cur - 1;
                visited[cur - 1] = 1;
            }

        if (cur % width < width - 1)
            if (visited[cur + 1] == 0 && pic[cur + 1] == 255) {
                stack.data[stack.size++] = cur + 1;
                visited[cur + 1] = 1;
            }

        if (cur >= width && visited[cur - width] == 0 && pic[cur - width] == 255) {
            stack.data[stack.size++] = cur - width;
            visited[cur - width] = 1;
        }

        if (cur < width * (height - 1) && visited[cur + width] == 0 && pic[cur + width] == 255) {
            stack.data[stack.size++] = cur + width;
            visited[cur + width] = 1;
        }
    }
}

int inArea(int y, int x) {

    if (x > 720  && y < 260) { // 1
        return 0;
    }

    if (y < -139105.0/21.0 * x + 647.0/105.0) // 2
        return 0;

    if (y  < -34291.0/26.0 * x + 6447.0/130.0) {
        return 0;
    }

    if (y < 45 && x > 390) {
        return 0;
    }

    if (y > -1.5 * x + 630.0 && y < -2.5 * x + 1425.0 && y < 200) {
        return 0;
    }

    if (y > 58.0/3.0 * x - 27820.0/3.0 && y > 200 && y < 490) {
        return 0;
    }

    if (y > 19.0/8.0 * x - 5675.0/8.0 && y > 490 && y < 585) {
        return 0;
    }

    if (y > 62.0/55.0 * x - 323.0/11.0) {
        return 0;
    }

    return 1;
}

int main()
{
    const char* filename = "image.png";
    unsigned int width, height;
    int size;
    int bw_size;


    unsigned char* picture = load_png(filename, &width, &height);
    if (picture == NULL)
    {
        printf("Problem reading picture from the file %s. Error.\n", filename);
        return -1;
    }

    size = width * height * 4;
    bw_size = width * height;


    unsigned char* bw_pic = (unsigned char*)malloc(bw_size * sizeof(unsigned char));
    unsigned char* blr_pic = (unsigned char*)malloc(bw_size * sizeof(unsigned char));
    unsigned char* finish = (unsigned char*)malloc(size * sizeof(unsigned char));

    blackAndWhite(picture, bw_pic, bw_size);
    contrast(bw_pic, bw_size);
    convert(bw_pic, finish, bw_size);

    write_png("finish.png", finish, width, height);


    int* red = (int*)malloc(bw_size * sizeof(int));
    int* visited = (int*)calloc(bw_size, sizeof(int));
    int ans = 0;

    stack.data = (int*)malloc(sizeof(int) * bw_size);
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            if (visited[i * width + j] == 0) {
                int count = 0;
                DFS(visited, bw_pic, width, height, i * width + j, &count);
                if (count < 8 && count > 0 && inArea(i, j)) {
                    ans++;
                    red[ans - 1] = i * width + j;
                }
            }
        }
    }

    printf("Количество танкеров: %d", ans);


    // изображение-проверка
    for (int i = 0; i < ans; i++) {
        finish[4 * red[i]] = 255;
        finish[4 * red[i] + 1] = 0;
        finish[4 * red[i] + 2] = 0;
        finish[4 * red[i] + 3] = 255;
    }

    write_png("finish_red.png", finish, width, height);


    // очистка памяти
    free(bw_pic);
    free(blr_pic);
    free(finish);
    free(picture);
    free(visited);
    free(stack.data);
    free(red);

    return 0;
}
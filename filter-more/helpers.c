#include "helpers.h"
#include <math.h>

// Convert image to grayscale
void grayscale(int height, int width, RGBTRIPLE image[height][width])
{
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            int gray;
            gray = round((image[i][j].rgbtBlue + image[i][j].rgbtGreen + image[i][j].rgbtRed) / 3.0);
            image[i][j].rgbtBlue = image[i][j].rgbtGreen = image[i][j].rgbtRed = gray;
        }
    }
    return;
}

// Reflect image horizontally
void reflect(int height, int width, RGBTRIPLE image[height][width])
{
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; 2 * j < width; j++)
        {
            RGBTRIPLE mirror[height][width];
            mirror[i][j] = image[i][width - (j + 1)];
            image[i][width - (j + 1)] = image[i][j];
            image[i][j] = mirror[i][j];
        }
    }
    return;
}

// Blur image
void blur(int height, int width, RGBTRIPLE image[height][width])
{
    RGBTRIPLE copy[height][width];
    // Creates a copy
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            copy[i][j] = image[i][j];
        }
    }

    for (int x = 0; x < height; x++)
    {
        for (int y = 0; y < width; y++)
        {
            int red, green, blue;
            red = green = blue = 0;
            float count = 0.0;

            for (int row = -1; row < 2; row++)
            {
                for (int col = -1; col < 2; col++)
                {
                    int a = x + row;
                    int b = y + col;
                    if (a < 0 || a > (height - 1) || b < 0 || b > (width - 1))
                    {
                        continue;
                    }
                    else
                    {
                        red += copy[a][b].rgbtRed;
                        green += copy[a][b].rgbtGreen;
                        blue += copy[a][b].rgbtBlue;
                        count++;
                    }
                }
            }
            image[x][y].rgbtRed = round(red / count);
            image[x][y].rgbtGreen = round(green / count);
            image[x][y].rgbtBlue = round(blue / count);
        }
    }
    return;
}

// Detect edges
void edges(int height, int width, RGBTRIPLE image[height][width])
{
    RGBTRIPLE copy[height][width];
    // Creates a copy
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            copy[i][j] = image[i][j];
        }
    }

    for (int x = 0; x < height; x++)
    {
        for (int y = 0; y < width; y++)
        {
            int red_gx, red_gy, green_gx, green_gy, blue_gx, blue_gy;
            red_gx = red_gy = green_gx = green_gy = blue_gx = blue_gy = 0;
            int gx[3][3] = {{-1, 0, 1}, {-2, 0, 2}, {-1, 0, 1}};
            int gy[3][3] = {{-1, -2, -1}, {0, 0, 0}, {1, 2, 1}};

            for (int row = -1; row < 2; row++)
            {
                for (int col = -1; col < 2; col++)
                {
                    int a = x + row;
                    int b = y + col;
                    int c = row + 1;
                    int d = col + 1;
                    if (a < 0 || a > (height - 1) || b < 0 || b > (width - 1))
                    {
                        continue;
                    }
                    else
                    {
                        red_gx += copy[a][b].rgbtRed * gx[c][d];
                        green_gx += copy[a][b].rgbtGreen * gx[c][d];
                        blue_gx += copy[a][b].rgbtBlue * gx[c][d];

                        red_gy += copy[a][b].rgbtRed * gy[c][d];
                        green_gy += copy[a][b].rgbtGreen * gy[c][d];
                        blue_gy += copy[a][b].rgbtBlue * gy[c][d];
                    }
                }
            }
            int red = round(sqrt(pow(red_gx, 2) + pow(red_gy, 2)));
            int green = round(sqrt(pow(green_gx, 2) + pow(green_gy, 2)));
            int blue = round(sqrt(pow(blue_gx, 2) + pow(blue_gy, 2)));

            image[x][y].rgbtRed = (red > 255) ? 255 : red;
            image[x][y].rgbtGreen = (green > 255) ? 255 : green;
            image[x][y].rgbtBlue = (blue > 255) ? 255 : blue;
        }
    }
    return;
}

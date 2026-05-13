#include "helpers.h"
#include <math.h>

// Convert image to grayscale
void grayscale(int height, int width, RGBTRIPLE image[height][width])
{
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            int average = (((image[i][j].rgbtRed + image[i][j].rgbtGreen + image[i][j].rgbtBlue) / 3.0) + 0.5);

            image[i][j].rgbtRed = average;
            image[i][j].rgbtGreen = average;
            image[i][j].rgbtBlue = average;
        }
    }
    return;
}

// Reflect image horizontally
void reflect(int height, int width, RGBTRIPLE image[height][width])
{
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < (width / 2); j++)
        {
            RGBTRIPLE temp;

            temp = image[i][j];
            image[i][j] = image[i][width - j - 1];
            image[i][width - j - 1] = temp;
        }
    }
    return;
}

// Blur image
void blur(int height, int width, RGBTRIPLE image[height][width])
{
    RGBTRIPLE copy[height][width];

    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            copy[i][j] = image[i][j];
        }
    }

    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            float Redbox_average = 0.0;
            float Greenbox_average = 0.0;
            float Bluebox_average = 0.0;

            int box_counter = 0;

            for (int k = i - 1; k <= i + 1; k++)
            {
                for (int l = j - 1; l <= j + 1; l++)
                {
                    if (((k >= 0) && (k <= height - 1)) && ((l >= 0) && (l <= width - 1)))
                    {
                        Redbox_average += copy[k][l].rgbtRed;
                        Greenbox_average += copy[k][l].rgbtGreen;
                        Bluebox_average += copy[k][l].rgbtBlue;

                        box_counter++;
                    }
                    else
                    {
                        Redbox_average += 0;
                        Greenbox_average += 0;
                        Bluebox_average += 0;
                    }
                }
            }

            image[i][j].rgbtRed = ((Redbox_average / box_counter) + 0.5);
            image[i][j].rgbtGreen = ((Greenbox_average / box_counter) + 0.5);
            image[i][j].rgbtBlue = ((Bluebox_average / box_counter) + 0.5);
        }
    }

    return;
}


// Detect edges
void edges(int height, int width, RGBTRIPLE image[height][width])
{
    RGBTRIPLE copy[height][width];

    int GX_ARRAY[] = {-1, 0, 1, -2, 0, 2, -1, 0, 1};
    int GY_ARRAY[] = {-1, -2, -1, 0, 0, 0, 1, 2, 1};

    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            copy[i][j] = image[i][j];
        }
    }

    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            float GX_RED = 0;
            float GY_RED = 0;
            float GX_GREEN = 0;
            float GY_GREEN = 0;
            float GX_BLUE = 0;
            float GY_BLUE = 0;

            int counter = 0;

            for (int k = i - 1; k <= i + 1; k++)
            {
                for (int l = j - 1; l <= j + 1; l++)
                {
                    if ((k >= 0 && k < height) && (l >= 0 && l < width))
                    {
                        GX_RED += ((float) copy[k][l].rgbtRed * GX_ARRAY[counter]);
                        GY_RED += ((float) copy[k][l].rgbtRed * GY_ARRAY[counter]);
                        GX_GREEN += ((float) copy[k][l].rgbtGreen * GX_ARRAY[counter]);
                        GY_GREEN += ((float) copy[k][l].rgbtGreen * GY_ARRAY[counter]);
                        GX_BLUE += ((float) copy[k][l].rgbtBlue * GX_ARRAY[counter]);
                        GY_BLUE += ((float) copy[k][l].rgbtBlue * GY_ARRAY[counter]);

                        counter++;
                    }
                    else
                    {
                        GX_RED += 0;
                        GY_RED += 0;
                        GX_GREEN += 0;
                        GY_GREEN += 0;
                        GX_BLUE += 0;
                        GY_BLUE += 0;

                        counter++;
                    }
                }
            }

            float GXY_RED = sqrt((GX_RED * GX_RED) + (GY_RED * GY_RED));
            if (GXY_RED > 255)
            {
                GXY_RED = 255;
            }
            float GXY_GREEN = sqrt((GX_GREEN * GX_GREEN) + (GY_GREEN * GY_GREEN));
            if (GXY_GREEN > 255)
            {
                GXY_GREEN = 255;
            }
            float GXY_BLUE = sqrt((GX_BLUE * GX_BLUE) + (GY_BLUE * GY_BLUE));
            if (GXY_BLUE > 255)
            {
                GXY_BLUE = 255;
            }

            image[i][j].rgbtRed = (GXY_RED + 0.5);
            image[i][j].rgbtGreen = (GXY_GREEN + 0.5);
            image[i][j].rgbtBlue = (GXY_BLUE + 0.5);
        }
    }

    return;
}

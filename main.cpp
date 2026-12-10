#include <iostream>
#include <vector>
#include <fstream>
#include <cmath>
#include <algorithm>
#include <string>

using namespace std;

class Image
{
private:
    int width, height, maxVal, channels;
    vector<vector<vector<int>>> data;

public:
    Image()
    {
        width = 0;
        height = 0;
        maxVal = 255;
        channels = 3;
    }

    Image(int w, int h, int ch = 3)
    {
        width = w;
        height = h;
        maxVal = 255;
        channels = ch;
        data.resize(height, vector<vector<int>>(width, vector<int>(channels, 0)));
    }

    int getWidth() const { return width; }
    int getHeight() const { return height; }
    int getChannels() const { return channels; }

    void setChannels(int ch)
    {
        channels = ch;
        for (int y = 0; y < height; y++)
        {
            for (int x = 0; x < width; x++)
            {
                data[y][x].resize(channels, 0);
            }
        }
    }

    int &operator()(int y, int x, int channel)
    {
        return data[y][x][channel];
    }

    const int &operator()(int y, int x, int channel) const
    {
        return data[y][x][channel];
    }

    bool loadPPM(const string &filename)
    {
        ifstream file(filename);
        if (!file.is_open())
        {
            cerr << "Error: Could not open file " << filename << endl;
            return false;
        }

        string format;
        file >> format;
        if (format != "P3")
        {
            cerr << "Error: Only P3 PPM format is supported" << endl;
            return false;
        }

        file >> width >> height >> maxVal;
        channels = 3;
        data.resize(height, vector<vector<int>>(width, vector<int>(channels, 0)));

        for (int y = 0; y < height; y++)
        {
            for (int x = 0; x < width; x++)
            {
                for (int c = 0; c < channels; c++)
                {
                    file >> data[y][x][c];
                }
            }
        }

        file.close();
        return true;
    }

    bool savePPM(const string &filename) const
    {
        ofstream file(filename);
        if (!file.is_open())
        {
            cerr << "Error: Could not create file " << filename << endl;
            return false;
        }

        file << "P3\n"
             << width << " " << height << "\n"
             << maxVal << "\n";

        for (int y = 0; y < height; y++)
        {
            for (int x = 0; x < width; x++)
            {
                if (channels == 1)
                {

                    int gray = data[y][x][0];
                    file << gray << " " << gray << " " << gray << " ";
                }
                else
                {

                    for (int c = 0; c < 3; c++)
                    {
                        file << data[y][x][c] << " ";
                    }
                }
            }
            file << "\n";
        }

        file.close();
        return true;
    }

    void print() const
    {
        cout << "Image " << width << "x" << height << " (" << channels << " channels):\n";
        for (int y = 0; y < height; y++)
        {
            for (int x = 0; x < width; x++)
            {
                cout << "(";
                for (int c = 0; c < channels; c++)
                {
                    cout << data[y][x][c];
                    if (c < channels - 1)
                        cout << ",";
                }
                cout << ") ";
            }
            cout << endl;
        }
    }
};

// --- START: MEMBER 1 (convertToGrayscale) ---

Image convertToGrayscale(const Image& input) {
    int height = input.getHeight();
    int width = input.getWidth();
    Image output(width, height, 1);

    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            int r = input(y, x, 0);
            int g = input(y, x, 1);
            int b = input(y, x, 2);
            output(y, x, 0) = (int)(0.299 * r + 0.587 * g + 0.114 * b);
        }
    }

    return output;
}
// --- END: MEMBER 1 (convertToGrayscale) ---

// --- START: MEMBER 2 (flipHorizontal) ---

Image flipHorizontal(const Image &input)
{
    int height = input.getHeight();
    int width = input.getWidth();
    int channels = input.getChannels();
    Image output(width, height, channels);

    return output;
}
// --- END: MEMBER 2 (flipHorizontal) ---

Image flipHorizontal(const Image& input) {
    int height = input.getHeight();
    int width = input.getWidth();
    int channels = input.getChannels();

    Image output(width, height, channels);

    // Flip image horizontally
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            for (int c = 0; c < channels; c++) {
                output(y, width - 1 - x, c) = input(y, x, c);
            }
        }
    }

    return output;
}

// --- START: MEMBER 3 (flipVertical) ---

Image flipVertical(const Image &input)
{
    int height = input.getHeight();
    int width = input.getWidth();
    int channels = input.getChannels();
    Image output(width, height, channels);

    // Row y of the output is row (height - 1 - y) of the input.
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            for (int c = 0; c < channels; c++) {
                output(y, x, c) = input(height - 1 - y, x, c);
            }
        }
    }

    return output;
}
// --- END: MEMBER 3 (flipVertical) ---

// --- START: MEMBER 4 (adjustBrightness) ---

Image adjustBrightness(const Image &input, int value)
{
    int height = input.getHeight();
    int width = input.getWidth();
    int channels = input.getChannels();
    Image output(width, height, channels);

    for (int y = 0; y < height; y++)
    {
        for (int x = 0; x < width; x++)
        {
            for (int c = 0; c < channels; c++)
            {
                int newValue = input(y, x, c) + value;
                output(y, x, c) = max(0, min(255, newValue));
            }
        }
    }

    return output;
}
// --- END: MEMBER 4 (adjustBrightness) ---

// --- START: MEMBER 5 (adjustContrast) ---

Image adjustContrast(const Image &input, float factor)
{
    int height = input.getHeight();
    int width = input.getWidth();
    int channels = input.getChannels();
    Image output(width, height, channels);
    for(int y = 0; y < height; y++)
    {
        for(int x = 0; x < width; x++)
        {
            for(int c = 0; c < channels; c++)
            {
                float newValue = factor * (input(y, x, c) - 128) + 128;
                
                output(y, x, c) = max(0, min(255, (int)newValue));
            }
        }
    }

    return output;
}
// --- END: MEMBER 5 (adjustContrast) ---

// --- START: MEMBER 6 (applyBlur) ---

Image applyBlur(const Image &input)
{
    int height = input.getHeight();
    int width = input.getWidth();
    int channels = input.getChannels();
    Image output(width, height, channels);


    for(int row = 1; row<height-1; row++){      //row represents y
        for(int col = 1; col<width-1; col++){   //col represents x
            for(int c = 0; c<channels; c++){
                int sum = 0;
                for(int ky = -1; ky<2; ky++)
                {
                    for(int kx = -1; kx<2; kx++)
                    {
                        sum += input(row+ky,col+kx,c);
                    }
                }
                output(row,col,c) = sum/9;
            }
        }
    }
    return output;
}
// --- END: MEMBER 6 (applyBlur) ---

// --- START: MEMBER 4 (rotate90) ---

Image rotate90(const Image &input)
{
    int height = input.getHeight();
    int width = input.getWidth();
    int channels = input.getChannels();
    Image output(height, width, channels);

    for (int y = 0; y < height; y++)
    {
        for (int x = 0; x < width; x++)
        {
            for (int c = 0; c < channels; c++)
            {
                output(x, height - 1 - y, c) = input(y, x, c);
            }
        }
    }

    return output;
}
// --- END: MEMBER 4 (rotate90) ---

void createTestImage(const string &filename)
{
    Image img(4, 4);

    img(0, 0, 0) = 255;
    img(0, 0, 1) = 0;
    img(0, 0, 2) = 0;
    img(0, 1, 0) = 0;
    img(0, 1, 1) = 255;
    img(0, 1, 2) = 0;
    img(0, 2, 0) = 0;
    img(0, 2, 1) = 0;
    img(0, 2, 2) = 255;
    img(0, 3, 0) = 255;
    img(0, 3, 1) = 255;
    img(0, 3, 2) = 255;

    img(1, 0, 0) = 255;
    img(1, 0, 1) = 255;
    img(1, 0, 2) = 0;
    img(1, 1, 0) = 255;
    img(1, 1, 1) = 0;
    img(1, 1, 2) = 255;
    img(1, 2, 0) = 0;
    img(1, 2, 1) = 255;
    img(1, 2, 2) = 255;
    img(1, 3, 0) = 128;
    img(1, 3, 1) = 128;
    img(1, 3, 2) = 128;

    img(2, 0, 0) = 255;
    img(2, 0, 1) = 128;
    img(2, 0, 2) = 0;
    img(2, 1, 0) = 128;
    img(2, 1, 1) = 255;
    img(2, 1, 2) = 0;
    img(2, 2, 0) = 128;
    img(2, 2, 1) = 0;
    img(2, 2, 2) = 255;
    img(2, 3, 0) = 255;
    img(2, 3, 1) = 128;
    img(2, 3, 2) = 128;

    img(3, 0, 0) = 128;
    img(3, 0, 1) = 255;
    img(3, 0, 2) = 128;
    img(3, 1, 0) = 128;
    img(3, 1, 1) = 128;
    img(3, 1, 2) = 255;
    img(3, 2, 0) = 255;
    img(3, 2, 1) = 255;
    img(3, 2, 2) = 128;
    img(3, 3, 0) = 0;
    img(3, 3, 1) = 0;
    img(3, 3, 2) = 0;

    img.savePPM(filename);
    cout << "Created 4x4 test image: " << filename << endl;

    cout << "\nOriginal image data:\n";
    img.print();
}

int main()
{
    cout << "Image Processing with Matrices - Student Project\n";
    cout << "================================================\n\n";

    createTestImage("test_image.ppm");

    Image input;
    if (!input.loadPPM("test_image.ppm"))
    {
        cerr << "Failed to load image. Exiting.\n";
        return 1;
    }

    cout << "\nImage loaded successfully. Dimensions: "
         << input.getWidth() << "x" << input.getHeight() << "\n\n";

    cout << "Applying image transformations...\n";

    Image gray = convertToGrayscale(input);
    gray.savePPM("gray_image.ppm");
    cout << "- Grayscale conversion completed\n";
    cout << "Grayscale image data:\n";
    gray.print();
    cout << endl;

    Image flippedH = flipHorizontal(input);
    flippedH.savePPM("flipped_horizontal.ppm");
    cout << "- Horizontal flip completed\n";
    cout << "Horizontally flipped image data:\n";
    flippedH.print();
    cout << endl;

    Image flippedV = flipVertical(input);
    flippedV.savePPM("flipped_vertical.ppm");
    cout << "- Vertical flip completed\n";
    cout << "Vertically flipped image data:\n";
    flippedV.print();
    cout << endl;

    Image bright = adjustBrightness(input, 50);
    bright.savePPM("bright_image.ppm");
    cout << "- Brightness adjustment completed\n";
    cout << "Brightness adjusted image data:\n";
    bright.print();
    cout << endl;

    Image contrast = adjustContrast(input, 1.5f);
    contrast.savePPM("contrast_image.ppm");
    cout << "- Contrast adjustment completed\n";
    cout << "Contrast adjusted image data:\n";
    contrast.print();
    cout << endl;

    Image blur = applyBlur(input);
    blur.savePPM("blurred_image.ppm");
    cout << "- Blur filter completed\n";
    cout << "Blurred image data:\n";
    blur.print();
    cout << endl;

    Image rotated = rotate90(input);
    rotated.savePPM("rotated90_image.ppm");
    cout << "- 90-degree rotation completed\n";
    cout << "Rotated image data:\n";
    rotated.print();
    cout << endl;

    cout << "\nAll operations completed successfully!\n";
    cout << "Check the generated PPM files to see the results.\n";
    cout << "Use an image viewer that supports PPM format or convert them to PNG/JPG.\n";

    return 0;
}


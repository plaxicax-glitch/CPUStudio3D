#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <vector>

namespace {
constexpr int W = 960;
constexpr int H = 600;
constexpr float PI = 3.1415926535f;
struct V3 { float x,y,z; };
struct V2 { float x,y; };
struct Color { std::uint8_t r,g,b; };
struct Vertex { V3 p; };

std::vector<std::uint32_t> pixels(W * H);
std::vector<float> depth(W * H);
BITMAPINFO bitmapInfo{};
float angleY = 0.0f;

V3 rotatePoint(V3 p, float a) {
    const float c = std::cos(a), s = std::sin(a);
    const float x = p.x*c + p.z*s;
    const float z = -p.x*s + p.z*c;
    const float cy = std::cos(a*0.63f), sy = std::sin(a*0.63f);
    return {x, p.y*cy - z*sy, p.y*sy + z*cy + 4.2f};
}
V2 project(V3 p) {
    const float f = 520.0f / p.z;
    return {W*0.5f + p.x*f, H*0.5f - p.y*f};
}
void putPixel(int x, int y, float z, Color c) {
    if (x < 0 || y < 0 || x >= W || y >= H) return;
    const int i = y*W+x;
    if (z >= depth[i]) return;
    depth[i] = z;
    pixels[i] = 0xFF000000u | (std::uint32_t(c.r)<<16) | (std::uint32_t(c.g)<<8) | c.b;
}
float edge(V2 a, V2 b, V2 p) {
    return (p.x-a.x)*(b.y-a.y) - (p.y-a.y)*(b.x-a.x);
}
void triangle(V3 a3, V3 b3, V3 c3, Color color) {
    V2 a=project(a3), b=project(b3), c=project(c3);
    const float area=edge(a,b,c);
    if (std::abs(area)<0.001f) return;
    int minX=std::max(0,(int)std::floor(std::min({a.x,b.x,c.x})));
    int maxX=std::min(W-1,(int)std::ceil(std::max({a.x,b.x,c.x})));
    int minY=std::max(0,(int)std::floor(std::min({a.y,b.y,c.y})));
    int maxY=std::min(H-1,(int)std::ceil(std::max({a.y,b.y,c.y})));
    for(int y=minY;y<=maxY;++y) for(int x=minX;x<=maxX;++x) {
        V2 p{float(x)+0.5f,float(y)+0.5f};
        float w0=edge(b,c,p)/area, w1=edge(c,a,p)/area, w2=edge(a,b,p)/area;
        if(w0>=0 && w1>=0 && w2>=0) {
            float z=1.0f/(w0/a3.z+w1/b3.z+w2/c3.z);
            putPixel(x,y,z,color);
        }
    }
}
void clearFrame() {
    std::fill(pixels.begin(),pixels.end(),0xFF202631u);
    std::fill(depth.begin(),depth.end(),1.0e9f);
}
void drawGrid() {
    for(int x=0;x<W;x+=40) for(int y=0;y<H;y++) {
        if(x>=0 && x<W) pixels[y*W+x]=0xFF29313Du;
    }
    for(int y=H/2;y<H;y+=40) for(int x=0;x<W;x++) pixels[y*W+x]=0xFF29313Du;
}
void render() {
    clearFrame(); drawGrid();
    const std::array<V3,8> cube{{
        {-1,-1,-1},{1,-1,-1},{1,1,-1},{-1,1,-1},
        {-1,-1,1},{1,-1,1},{1,1,1},{-1,1,1}
    }};
    std::array<V3,8> v{};
    for(int i=0;i<8;++i) v[i]=rotatePoint(cube[i],angleY);
    struct Face { int a,b,c,d; Color color; };
    const std::array<Face,6> faces{{
        {0,1,2,3,{70,145,220}}, {4,7,6,5,{55,115,185}},
        {0,4,5,1,{65,130,205}}, {3,2,6,7,{90,165,235}},
        {1,5,6,2,{45,100,165}}, {0,3,7,4,{80,150,215}}
    }};
    for(const auto& f:faces) {
        triangle(v[f.a],v[f.b],v[f.c],f.color);
        triangle(v[f.a],v[f.c],v[f.d],f.color);
    }
    angleY += 0.012f;
}
LRESULT CALLBACK windowProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch(msg) {
    case WM_CREATE: SetTimer(hwnd,1,16,nullptr); return 0;
    case WM_TIMER: render(); InvalidateRect(hwnd,nullptr,FALSE); return 0;
    case WM_PAINT: {
        PAINTSTRUCT ps; HDC dc=BeginPaint(hwnd,&ps);
        StretchDIBits(dc,0,0,W,H,0,0,W,H,pixels.data(),&bitmapInfo,DIB_RGB_COLORS,SRCCOPY);
        EndPaint(hwnd,&ps); return 0;
    }
    case WM_DESTROY: KillTimer(hwnd,1); PostQuitMessage(0); return 0;
    }
    return DefWindowProcW(hwnd,msg,wp,lp);
}
}
int WINAPI wWinMain(HINSTANCE instance,HINSTANCE, PWSTR,int show) {
    bitmapInfo.bmiHeader.biSize=sizeof(BITMAPINFOHEADER);
    bitmapInfo.bmiHeader.biWidth=W;
    bitmapInfo.bmiHeader.biHeight=-H;
    bitmapInfo.bmiHeader.biPlanes=1;
    bitmapInfo.bmiHeader.biBitCount=32;
    bitmapInfo.bmiHeader.biCompression=BI_RGB;
    const wchar_t CLASS_NAME[]=L"CPUStudio3DWindow";
    WNDCLASSW wc{}; wc.lpfnWndProc=windowProc; wc.hInstance=instance;
    wc.lpszClassName=CLASS_NAME; wc.hCursor=LoadCursor(nullptr,IDC_ARROW);
    wc.hbrBackground=(HBRUSH)(COLOR_WINDOW+1);
    if(!RegisterClassW(&wc)) return 1;
    HWND hwnd=CreateWindowExW(0,CLASS_NAME,L"CPU Studio 3D - CPU Software Renderer",
        WS_OVERLAPPEDWINDOW,CW_USEDEFAULT,CW_USEDEFAULT,W,H,nullptr,nullptr,instance,nullptr);
    if(!hwnd) return 2;
    ShowWindow(hwnd,show);
    MSG msg{}; while(GetMessageW(&msg,nullptr,0,0)>0) { TranslateMessage(&msg); DispatchMessageW(&msg); }
    return (int)msg.wParam;
}

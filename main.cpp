#include "range.hpp"

App app;
ID2D1HwndRenderTarget *rt=nullptr;
HCURSOR menuCursor(int action){return LoadCursor(nullptr,(action==EditSens||action==ProQuery||action==ProDpi)?IDC_IBEAM:action==PickPixel?IDC_CROSS:action?IDC_HAND:IDC_ARROW);}

bool initGraphics(){
    if(FAILED(CoInitializeEx(nullptr,COINIT_APARTMENTTHREADED)))return false;
    return SUCCEEDED(D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED,&factory))
        &&SUCCEEDED(DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED,__uuidof(IDWriteFactory),(IUnknown**)&fonts))
        &&SUCCEEDED(CoCreateInstance(CLSID_WICImagingFactory,nullptr,CLSCTX_INPROC_SERVER,IID_PPV_ARGS(&images)));
}
void shutdownGraphics(){
    for(auto &t:formats)drop(t.second);
    drop(rt);drop(images);drop(fonts);drop(factory);CoUninitialize();
}
LRESULT CALLBACK WindowProc(HWND hwnd,UINT m,WPARAM wp,LPARAM lp){
    static int pressed=0;
    switch(m){
    case WM_INPUT:{
        if(app.page==Arena&&app.locked&&GET_RAWINPUT_CODE_WPARAM(wp)==RIM_INPUT){
            RAWINPUT report{};UINT size=sizeof(report);
            if(GetRawInputData((HRAWINPUT)lp,RID_INPUT,&report,&size,sizeof(RAWINPUTHEADER))!=UINT(-1)&&report.header.dwType==RIM_TYPEMOUSE){
                auto &mo=report.data.mouse;
                if(!(mo.usFlags&MOUSE_MOVE_ABSOLUTE))app.rawMove(mo.lLastX,mo.lLastY,(mo.usButtonFlags&RI_MOUSE_LEFT_BUTTON_DOWN)!=0,now());
            }
        }
        break;
    }
    case WM_SETCURSOR:
        if(LOWORD(lp)==HTCLIENT){SetCursor(app.locked?nullptr:menuCursor(app.hover));return TRUE;}
        break;
    case WM_ACTIVATEAPP:if(!wp){pressed=0;app.pause(L"A app perdeu o foco. A ronda vai recomeçar.");}break;
    case WM_KILLFOCUS:pressed=0;if(app.editing)app.finishEdit();if(app.page==Pros)app.proFocus(None);app.pause();break;
    case WM_MOUSEWHEEL:
        if(app.page==Pros){
            app.pros.wheel+=GET_WHEEL_DELTA_WPARAM(wp);
            int steps=app.pros.wheel/WHEEL_DELTA;app.pros.wheel%=WHEEL_DELTA;
            if(steps){app.pros.turn(-steps);app.dirty=true;}
            return 0;
        }
        break;
    case WM_KEYDOWN:
        if(app.page==Picker&&wp>=VK_LEFT&&wp<=VK_DOWN){app.key((int)wp);return 0;}
        if((wp==VK_TAB||wp==VK_RETURN||wp==VK_ESCAPE)&&(lp&(1L<<30)))return 0;
        if(!app.fieldKey((int)wp,GetKeyState(VK_CONTROL)<0,GetKeyState(VK_SHIFT)<0)&&!(lp&(1L<<30)))app.key((int)wp);
        return 0;
    case WM_CHAR:app.typeChar((wchar_t)wp);return 0;
    case WM_LBUTTONDOWN:
        if(!app.locked){
            pressed=app.at(GET_X_LPARAM(lp),GET_Y_LPARAM(lp));
            if(app.page==Pros&&app.pros.field&&app.pros.field!=pressed)app.proFocus(None);
            if(pressed==PickPixel){app.pickAt(GET_X_LPARAM(lp),GET_Y_LPARAM(lp));pressed=0;}
            else if(pressed==EditSens){
                if(app.editing){
                    float k=min(app.width/W,app.height/H);
                    float x=(GET_X_LPARAM(lp)-(app.width-W*k)*.5f)/k;
                    app.anchor=app.caret=clamp(int(round((x-108)/11)),0,int(app.sensInput.size()));
                    app.dirty=true;
                }else app.editFocus();
                pressed=0;
            }else if(app.editing&&pressed!=ClearSens)app.finishEdit();
        }
        return 0;
    case WM_LBUTTONUP:{
        int p=pressed;pressed=0;
        if(!app.locked&&p&&p==app.at(GET_X_LPARAM(lp),GET_Y_LPARAM(lp)))app.action(p);
        return 0;
    }
    case WM_MOUSEMOVE:{
        if(app.locked)return 0;
        int a=app.at(GET_X_LPARAM(lp),GET_Y_LPARAM(lp));
        if(a==PickPixel&&(wp&MK_LBUTTON))app.pickAt(GET_X_LPARAM(lp),GET_Y_LPARAM(lp));
        if(a!=app.hover){app.hover=a;SetCursor(menuCursor(a));app.dirty=true;}
        return 0;
    }
    case WM_GETMINMAXINFO:{
        MINMAXINFO *mi=(MINMAXINFO*)lp;mi->ptMinTrackSize=POINT{770,525};return 0;
    }
    case WM_DPICHANGED:
        if(!app.screen){auto p=(RECT*)lp;SetWindowPos(hwnd,nullptr,p->left,p->top,p->right-p->left,p->bottom-p->top,SWP_NOZORDER|SWP_NOACTIVATE);}
        return 0;
    case WM_SIZE:
        if(wp==SIZE_MINIMIZED){app.pause();return 0;}
        app.width=max(1,(int)LOWORD(lp));app.height=max(1,(int)HIWORD(lp));
        if(rt&&FAILED(rt->Resize(SizeU(app.width,app.height))))drop(rt);
        app.dirty=true;return 0;
    case WM_ERASEBKGND:return 1;
    case WM_PAINT:ValidateRect(hwnd,nullptr);app.dirty=true;return 0;
    case WM_DESTROY:if(app.editing)app.finishEdit();if(app.page==Pros)app.proFocus(None);app.lock(false);PostQuitMessage(0);return 0;
    }
    return DefWindowProc(hwnd,m,wp,lp);
}

#ifndef VERIFY
int WINAPI wWinMain(HINSTANCE instance,HINSTANCE,LPWSTR,int){
    SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    HANDLE singleton=CreateMutexW(nullptr,FALSE,L"Local\\VetorAim-Calibration-PC-v2");
    if(singleton&&GetLastError()==ERROR_ALREADY_EXISTS){
        HWND existing=FindWindowW(L"VetorAimWnd",nullptr);
        if(existing){if(IsIconic(existing))ShowWindow(existing,SW_RESTORE);SetForegroundWindow(existing);}
        CloseHandle(singleton);return 0;
    }
    if(!initGraphics()){MessageBoxW(nullptr,L"Não foi possível iniciar o Direct2D.",L"Vetor",MB_ICONERROR);return 1;}
    WNDCLASSEXW wc{};wc.cbSize=sizeof(wc);wc.hInstance=instance;wc.lpfnWndProc=WindowProc;
    wc.lpszClassName=L"VetorAimWnd";wc.hIcon=LoadIconW(instance,MAKEINTRESOURCEW(1));
    wc.hCursor=LoadCursor(nullptr,IDC_ARROW);wc.style=CS_HREDRAW|CS_VREDRAW;
    RegisterClassExW(&wc);
    RECT desk{};SystemParametersInfo(SPI_GETWORKAREA,0,&desk,0);
    float scale=min({(desk.right-desk.left-32)/W,(desk.bottom-desk.top-70)/H,max(1.0f,GetDpiForSystem()/96.f)});
    RECT wanted{0,0,(LONG)round(W*scale),(LONG)round(H*scale)};
    AdjustWindowRectExForDpi(&wanted,WS_OVERLAPPEDWINDOW,FALSE,0,GetDpiForSystem());
    int w=wanted.right-wanted.left,h=wanted.bottom-wanted.top;
    app.h=CreateWindowExW(0,wc.lpszClassName,L"Vetor 2.1   •   Sensibilidade para VALORANT",WS_OVERLAPPEDWINDOW,
        (desk.left+desk.right-w)/2,(desk.top+desk.bottom-h)/2,w,h,nullptr,nullptr,instance,nullptr);
    if(!app.h)return 2;
    BOOL dark=TRUE;DwmSetWindowAttribute(app.h,20,&dark,sizeof(dark));
    COLORREF color=RGB(14,14,20);DwmSetWindowAttribute(app.h,35,&color,sizeof(color));
    RAWINPUTDEVICE rid{0x01,0x02,0,app.h};
    app.raw=RegisterRawInputDevices(&rid,1,sizeof(rid))!=0;
    app.load();
    ShowWindow(app.h,SW_SHOW);UpdateWindow(app.h);
    MSG msg{};bool run=true;
    while(run){
        for(int count=0;count<512&&PeekMessageW(&msg,nullptr,0,0,PM_REMOVE);++count){
            if(msg.message==WM_QUIT){run=false;break;}
            TranslateMessage(&msg);DispatchMessageW(&msg);
        }
        if(!run)break;
        double t=now();
        if(app.toastUntil&&t>app.toastUntil){app.toastUntil=0;app.dirty=true;}
        if(app.page==Arena)app.advance(t);
        if((app.dirty||app.page==Arena)&&!IsIconic(app.h)){
            if(!rt){
                auto props=RenderTargetProperties(D2D1_RENDER_TARGET_TYPE_DEFAULT,PixelFormat(),96,96);
                if(FAILED(factory->CreateHwndRenderTarget(props,HwndRenderTargetProperties(app.h,SizeU(app.width,app.height)),&rt))){
                    app.lock(false);MessageBoxW(app.h,L"Falha ao criar a superfície gráfica.",L"Vetor",MB_ICONERROR);break;
                }
            }
            app.dirty=false;app.paint(rt,t);
            HRESULT hr=rt->EndDraw();
            if(FAILED(hr)){drop(rt);app.pause();app.dirty=true;Sleep(20);}
        }else MsgWaitForMultipleObjectsEx(0,nullptr,app.toastUntil?90:INFINITE,QS_ALLINPUT,MWMO_INPUTAVAILABLE);
    }
    PlaySoundW(nullptr,nullptr,0);app.lock(false);shutdownGraphics();
    if(singleton)CloseHandle(singleton);
    return 0;
}
#else
#include "test.hpp"
#endif


#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#include <stdio.h>
#define GL_SILENCE_DEPRECATION
#if defined(IMGUI_IMPL_OPENGL_ES2)
#include <GLES2/gl2.h>
#endif
#include <GLFW/glfw3.h> // Will drag system OpenGL headers

// [Win32] Our example includes a copy of glfw3.lib pre-compiled with VS2010 to maximize ease of testing and compatibility with old VS compilers.
// To link with VS2010-era libraries, VS2015+ requires linking with legacy_stdio_definitions.lib, which we do using this pragma.
// Your own project should not be affected, as you are likely to link with a newer binary of GLFW that is adequate for your version of Visual Studio.
#if defined(_MSC_VER) && (_MSC_VER >= 1900) && !defined(IMGUI_DISABLE_WIN32_FUNCTIONS)
#pragma comment(lib, "legacy_stdio_definitions")
#endif

// This example can also compile and run with Emscripten! See 'Makefile.emscripten' for details.
#ifdef __EMSCRIPTEN__
#include "../libs/emscripten/emscripten_mainloop_stub.h"
#endif

static void glfw_error_callback(int error, const char* description)
{
    fprintf(stderr, "GLFW Error %d: %s\n", error, description);
}

void SetupCustomStyle() {
    ImGuiStyle& style = ImGui::GetStyle();
    ImVec4* colors = style.Colors;

    // Backgrounds
    colors[ImGuiCol_WindowBg]       = ImVec4(0.12f, 0.11f, 0.16f, 1.00f); // Dark purple background for side panels
    colors[ImGuiCol_ChildBg]        = ImVec4(0.16f, 0.15f, 0.22f, 1.00f); // Slightly lighter purple for inner boxes
    colors[ImGuiCol_PopupBg]        = ImVec4(0.16f, 0.15f, 0.22f, 1.00f);

    // Text
    colors[ImGuiCol_Text]           = ImVec4(0.90f, 0.90f, 0.95f, 1.00f);
    colors[ImGuiCol_TextDisabled]   = ImVec4(0.50f, 0.50f, 0.50f, 1.00f);

    // Buttons
    colors[ImGuiCol_Button]         = ImVec4(0.20f, 0.19f, 0.28f, 1.00f); // Dark buttons
    colors[ImGuiCol_ButtonHovered]  = ImVec4(0.30f, 0.29f, 0.38f, 1.00f);
    colors[ImGuiCol_ButtonActive]   = ImVec4(0.40f, 0.39f, 0.48f, 1.00f);

    // Play Button (Green)
    ImVec4 playGreen = ImVec4(0.20f, 0.85f, 0.15f, 1.00f);
    
    // Headers / Titles
    colors[ImGuiCol_Header]         = ImVec4(0.25f, 0.24f, 0.35f, 1.00f);
    colors[ImGuiCol_HeaderHovered]  = ImVec4(0.35f, 0.34f, 0.45f, 1.00f);
    colors[ImGuiCol_HeaderActive]   = ImVec4(0.45f, 0.44f, 0.55f, 1.00f);

    // Borders
    colors[ImGuiCol_Border]         = ImVec4(0.25f, 0.24f, 0.35f, 0.50f);
    colors[ImGuiCol_BorderShadow]   = ImVec4(0.00f, 0.00f, 0.00f, 0.00f);

    style.WindowRounding = 0.0f;
    style.ChildRounding = 8.0f;
    style.FrameRounding = 4.0f;
    style.ScrollbarRounding = 4.0f;
    style.ItemSpacing = ImVec2(10, 10);
    style.WindowPadding = ImVec2(0, 0); // No padding for main window to fit everything tight
}

void DrawLeftSidebar(float width, float height) {
    ImGui::SetNextWindowPos(ImVec2(0, 0));
    ImGui::SetNextWindowSize(ImVec2(width, height));
    
    // Transparent window, we'll draw background manually or rely on clear color
    ImGui::Begin("LeftSidebar", nullptr, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoBackground);
    
    // Draw solid background for sidebar
    ImDrawList* draw_list = ImGui::GetWindowDrawList();
    ImVec2 p = ImGui::GetCursorScreenPos();
    draw_list->AddRectFilled(ImVec2(0,0), ImVec2(width, height), IM_COL32(20, 18, 28, 255)); // Very dark purple

    ImGui::SetCursorPos(ImVec2(10, 20));
    // Placeholder for Logo
    ImGui::TextColored(ImVec4(0.5f, 0.0f, 1.0f, 1.0f), "[OWL]"); 
    
    ImGui::SetCursorPos(ImVec2(15, 80));
    // Green square icon placeholder
    draw_list->AddRectFilled(ImVec2(15, 80), ImVec2(45, 110), IM_COL32(50, 200, 50, 255), 5.0f);
    ImGui::SetCursorPos(ImVec2(22, 85));
    ImGui::Text(":-)");

    // Menu Icons (Placeholders using text)
    const char* icons[] = {"Home", "Sync", "Grp", "Fldr", "Msg", "Set"};
    float startY = 140.0f;
    for (int i = 0; i < 6; ++i) {
        ImGui::SetCursorPos(ImVec2(15, startY + (i * 50)));
        if (ImGui::Button(icons[i], ImVec2(40, 40))) {
            // Action
        }
    }

    ImGui::End();
}

void DrawTopNavBar(float startX, float width) {
    ImGui::SetNextWindowPos(ImVec2(startX, 0));
    ImGui::SetNextWindowSize(ImVec2(width, 50));
    
    ImGui::PushStyleColor(ImGuiCol_WindowBg, ImVec4(0.0f, 0.0f, 0.0f, 0.5f)); // Semi-transparent black over background
    ImGui::Begin("TopNavBar", nullptr, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoBackground);
    ImGui::PopStyleColor();

    ImGui::SetCursorPos(ImVec2(20, 15));
    ImGui::TextDisabled("OWL CLIENT");

    ImGui::SetCursorPos(ImVec2(150, 15));
    // Navigation Links
    ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1.0f, 1.0f, 1.0f, 1.0f)); // Active color
    ImGui::Text("BAŞLATICI");
    // Underline for active
    ImDrawList* draw_list = ImGui::GetWindowDrawList();
    ImVec2 p = ImGui::GetCursorScreenPos();
    draw_list->AddLine(ImVec2(p.x + 150, p.y + 18), ImVec2(p.x + 220, p.y + 18), IM_COL32(150, 50, 255, 255), 2.0f);
    ImGui::PopStyleColor();

    ImGui::SameLine(0, 30); ImGui::TextDisabled("HABERLER");
    ImGui::SameLine(0, 30); ImGui::TextDisabled("ARKADAŞLAR");
    ImGui::SameLine(0, 30); ImGui::TextDisabled("DOSYALAR");

    ImGui::End();
}

void DrawMainContentArea(float startX, float width, float height) {
    ImGui::SetNextWindowPos(ImVec2(startX, 0));
    ImGui::SetNextWindowSize(ImVec2(width, height));
    
    // In a real app, you would load an image texture and draw it as the background here.
    // For this example, we use a gradient or solid color to simulate the background.
    ImGui::PushStyleColor(ImGuiCol_WindowBg, ImVec4(0.4f, 0.2f, 0.5f, 1.0f)); // Simulating sunset purplish background
    ImGui::Begin("MainContent", nullptr, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoScrollbar);
    
    ImGui::SetCursorPos(ImVec2(50, 200));
    
    // Main Title Text (Simulated)
    ImGui::PushFont(ImGui::GetIO().Fonts->Fonts[0]); // Assuming default font, scaled up would be better
    ImGui::SetWindowFontScale(3.0f);
    ImGui::Text("SINIRSIZ");
    
    ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.5f, 0.2f, 0.8f, 1.0f)); // Purple outline-like text
    ImGui::Text("DÜNYALARA");
    ImGui::PopStyleColor();
    
    ImGui::Text("YELKEN AÇ.");
    ImGui::SetWindowFontScale(1.0f); // Reset scale
    ImGui::PopFont();

    ImGui::SetCursorPos(ImVec2(50, 380));
    ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.7f, 0.7f, 0.7f, 1.0f));
    ImGui::TextWrapped("Owl Client ile oyun deneyiminizi bir ust seviyeye tasiyin. En stabil surumler ve en hizli baglanti ile maceraya atilin.");
    ImGui::PopStyleColor();

    // The image itself would be drawn here using ImGui::Image() if you had the texture ID.
    // draw_list->AddImage((void*)(intptr_t)my_texture_id, ...);

    ImGui::End();
    ImGui::PopStyleColor();
}

void DrawBottomBar(float startX, float startY, float width) {
    ImGui::SetNextWindowPos(ImVec2(startX, startY));
    ImGui::SetNextWindowSize(ImVec2(width, 100));
    
    ImGui::PushStyleColor(ImGuiCol_WindowBg, ImVec4(0.05f, 0.05f, 0.05f, 1.0f)); // Dark grey/black bottom bar
    ImGui::Begin("BottomBar", nullptr, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoScrollbar);
    
    ImGui::SetCursorPos(ImVec2(20, 25));
    // Minecraft Icon Placeholder
    ImDrawList* draw_list = ImGui::GetWindowDrawList();
    ImVec2 p = ImGui::GetCursorScreenPos();
    draw_list->AddRectFilled(p, ImVec2(p.x + 40, p.y + 40), IM_COL32(139, 69, 19, 255)); // Brown square
    
    ImGui::SetCursorPos(ImVec2(70, 35));
    ImGui::SetWindowFontScale(1.5f);
    ImGui::Text("Minecraft");
    ImGui::SetWindowFontScale(1.0f);

    // Separator line
    draw_list->AddLine(ImVec2(p.x + 180, p.y - 10), ImVec2(p.x + 180, p.y + 60), IM_COL32(50, 50, 50, 255), 1.0f);

    ImGui::SetCursorPos(ImVec2(200, 25));
    // Fabric Icon Placeholder
    ImVec2 p2 = ImGui::GetCursorScreenPos();
    draw_list->AddRectFilled(p2, ImVec2(p2.x + 40, p2.y + 40), IM_COL32(200, 200, 200, 255)); // Light grey square
    
    ImGui::SetCursorPos(ImVec2(250, 35));
    ImGui::SetWindowFontScale(1.5f);
    ImGui::Text("Fabric");
    ImGui::SetWindowFontScale(1.0f);

    ImGui::SetCursorPos(ImVec2(350, 40));
    ImGui::TextDisabled("Versiyon: 1.21.11");

    // PLAY BUTTON
    ImGui::SetCursorPos(ImVec2(width - 200, 0)); // Align right
    ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.2f, 0.8f, 0.1f, 1.0f)); // Bright Green
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.3f, 0.9f, 0.2f, 1.0f));
    ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(0.1f, 0.7f, 0.0f, 1.0f));
    ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1.0f, 1.0f, 1.0f, 1.0f));
    ImGui::SetWindowFontScale(2.0f); // Big text
    
    if (ImGui::Button("OYNA", ImVec2(200, 100))) {
        // Launch Game Logic
    }
    
    ImGui::SetWindowFontScale(1.0f);
    ImGui::PopStyleColor(4);

    ImGui::End();
    ImGui::PopStyleColor();
}

void DrawRightSidebar(float startX, float width, float height) {
    ImGui::SetNextWindowPos(ImVec2(startX, 0));
    ImGui::SetNextWindowSize(ImVec2(width, height));
    
    ImGui::Begin("RightSidebar", nullptr, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove);
    
    ImGui::SetCursorPos(ImVec2(15, 20));
    
    // --- Profile Section ---
    ImGui::BeginChild("ProfileCard", ImVec2(width - 30, 80), true, ImGuiWindowFlags_NoScrollbar);
    ImDrawList* draw_list = ImGui::GetWindowDrawList();
    ImVec2 p = ImGui::GetCursorScreenPos();
    
    // Avatar placeholder
    draw_list->AddRectFilled(ImVec2(p.x + 10, p.y + 10), ImVec2(p.x + 50, p.y + 50), IM_COL32(50, 200, 50, 255), 4.0f);
    // Creeper face lines simulation
    draw_list->AddRectFilled(ImVec2(p.x + 20, p.y + 20), ImVec2(p.x + 28, p.y + 28), IM_COL32(0,0,0,255));
    draw_list->AddRectFilled(ImVec2(p.x + 32, p.y + 20), ImVec2(p.x + 40, p.y + 28), IM_COL32(0,0,0,255));
    draw_list->AddRectFilled(ImVec2(p.x + 26, p.y + 28), ImVec2(p.x + 34, p.y + 40), IM_COL32(0,0,0,255));

    ImGui::SetCursorPos(ImVec2(70, 15));
    ImGui::Text("Agnes");
    ImGui::SetCursorPos(ImVec2(70, 35));
    ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.7f, 0.4f, 1.0f, 1.0f)); // Purple text
    ImGui::TextSmall("PROFILI GORUNTULE >");
    ImGui::PopStyleColor();
    ImGui::EndChild();

    // --- News Section ---
    ImGui::SetCursorPos(ImVec2(15, 120));
    ImGui::TextDisabled("GUNCEL HABERLER");

    ImGui::SetCursorPos(ImVec2(15, 145));
    ImGui::BeginChild("NewsCard1", ImVec2(width - 30, 140), true, ImGuiWindowFlags_NoScrollbar);
    ImGui::SetCursorPos(ImVec2(10, 10));
    ImGui::TextDisabled("27.04.2024");
    
    ImGui::SetCursorPos(ImVec2(10, 40));
    ImGui::Text("Launcher Guncellendi!");
    
    ImGui::SetCursorPos(ImVec2(10, 70));
    ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.8f, 0.8f, 0.8f, 1.0f));
    ImGui::TextWrapped("Owl Client Launcher yeni yuzuyle yayinda!");
    ImGui::PopStyleColor();
    ImGui::EndChild();

    // --- Friends Section ---
    ImGui::SetCursorPos(ImVec2(15, 300));
    ImGui::TextDisabled("Arkadaslar");
    ImGui::SetCursorPos(ImVec2(15, 325));
    ImGui::Text("Su an cevrimici arkadasiniz yok.");

    ImGui::End();
}

int main(int, char**)
{
    // Setup window
    glfwSetErrorCallback(glfw_error_callback);
    if (!glfwInit())
        return 1;

    // Decide GL+GLSL versions
#if defined(IMGUI_IMPL_OPENGL_ES2)
    // GL ES 2.0 + GLSL 100
    const char* glsl_version = "#version 100";
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 2);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 0);
    glfwWindowHint(GLFW_CLIENT_API, GLFW_OPENGL_ES_API);
#elif defined(__APPLE__)
    // GL 3.2 + GLSL 150
    const char* glsl_version = "#version 150";
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 2);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);  // 3.2+ only
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);            // Required on Mac
#else
    // GL 3.0 + GLSL 130
    const char* glsl_version = "#version 130";
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 0);
    //glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);  // 3.2+ only
    //glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);            // 3.0+ only
#endif

    // Create window with graphics context
    GLFWwindow* window = glfwCreateWindow(1280, 720, "Owl Client Launcher", nullptr, nullptr);
    if (window == nullptr)
        return 1;
    glfwMakeContextCurrent(window);
    glfwSwapInterval(1); // Enable vsync

    // Setup Dear ImGui context
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO(); (void)io;
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;     // Enable Keyboard Controls
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad;      // Enable Gamepad Controls

    // Setup Dear ImGui style
    SetupCustomStyle();

    // Setup Platform/Renderer backends
    ImGui_ImplGlfw_InitForOpenGL(window, true);
#ifdef __EMSCRIPTEN__
    ImGui_ImplGlfw_InstallEmscriptenCanvasResizeCallback("#canvas");
#endif
    ImGui_ImplOpenGL3_Init(glsl_version);

    // Load Fonts
    // io.Fonts->AddFontFromFileTTF("c:\\Windows\\Fonts\\segoeui.ttf", 18.0f);

    ImVec4 clear_color = ImVec4(0.0f, 0.0f, 0.0f, 1.00f);

    while (!glfwWindowShouldClose(window))
    {
        glfwPollEvents();

        // Start the Dear ImGui frame
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        // Layout Constants
        int display_w, display_h;
        glfwGetFramebufferSize(window, &display_w, &display_h);
        
        float leftSidebarWidth = 80.0f;
        float rightSidebarWidth = 350.0f;
        float bottomBarHeight = 100.0f;
        
        float mainAreaWidth = display_w - leftSidebarWidth - rightSidebarWidth;
        float mainAreaHeight = display_h;

        // Draw UI Components
        DrawMainContentArea(leftSidebarWidth, mainAreaWidth, mainAreaHeight);
        DrawTopNavBar(leftSidebarWidth, mainAreaWidth);
        DrawBottomBar(leftSidebarWidth, display_h - bottomBarHeight, mainAreaWidth);
        
        // Draw Sidebars last to ensure they are on top if needed
        DrawLeftSidebar(leftSidebarWidth, display_h);
        DrawRightSidebar(display_w - rightSidebarWidth, rightSidebarWidth, display_h);

        // Rendering
        ImGui::Render();
        glViewport(0, 0, display_w, display_h);
        glClearColor(clear_color.x * clear_color.w, clear_color.y * clear_color.w, clear_color.z * clear_color.w, clear_color.w);
        glClear(GL_COLOR_BUFFER_BIT);
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

        glfwSwapBuffers(window);
    }

    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();

    glfwDestroyWindow(window);
    glfwTerminate();

    return 0;
}
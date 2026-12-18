#include "SDL3/SDL_events.h"
#include "SDL3/SDL_keycode.h"
#include "SDL3/SDL_stdinc.h"
#include <SDL3/SDL.h>
#include <SDL3/SDL_gpu.h>
#include <SDL3/SDL_main.h>
#include <SDL3_shadercross/SDL_shadercross.h>
#include <cstddef>

struct Vertex {
    float x, y, z;
    float r, g, b, a;
};

static Vertex vertices[] {
    {0.0f, 0.5f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f},
    {-0.5f, -0.5f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f},
    {0.5f, -0.5f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f}
};

struct UniformBuffer {
    float time;
};

static UniformBuffer timeUniform{};

int main(int argc, char** argv) {
    // SDL initialization
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("Failed to initialize SDL: %s", SDL_GetError());
        return -1;
    }

    // Window and GPU device
    SDL_Window* window;
    SDL_GPUDevice* device;

    // My app's metadata
    SDL_SetAppMetadata("Mipmap Game", "0.0.0", "com.barchitect.mipmapgame");

    window = SDL_CreateWindow("Window", 800, 600, 0);
    if (window == nullptr) {
        SDL_Log("Couldn't create window: %s", SDL_GetError());
        return -1;
    }

    device = SDL_CreateGPUDevice(
        SDL_ShaderCross_GetSPIRVShaderFormats(),
        true,
        nullptr
    );

    // SDL error checking
    if (device == nullptr) {
        SDL_Log("Could not create GPU device");
        return -1;
    }

    if (!SDL_ClaimWindowForGPUDevice(device, window)) {
        SDL_Log("GPU could not claim window");
        return -1;
    }

    // SHADERS Yahoo

    // Here is the vertex shader
    size_t vertexCodeSize;
    void* vertexCode = SDL_LoadFile("resources/shaders/vertex.spv", &vertexCodeSize);

    if (vertexCode == nullptr) {
        SDL_Log("Vertex shader file failed to load: %s", SDL_GetError());
        return -1;
    }

    // Vertex shader info
    SDL_ShaderCross_SPIRV_Info vertexInfo{};
    vertexInfo.bytecode = (Uint8*)vertexCode;
    vertexInfo.bytecode_size = vertexCodeSize;
    vertexInfo.entrypoint = "main";
    vertexInfo.shader_stage = SDL_SHADERCROSS_SHADERSTAGE_VERTEX;

    SDL_ShaderCross_GraphicsShaderMetadata* vertexMetadata = SDL_ShaderCross_ReflectGraphicsSPIRV(
        (Uint8*)vertexCode,
        vertexCodeSize,
        0
    );

    if (vertexMetadata == nullptr) {
        SDL_Log("Failed to reflect vertex shader SPIRV: %s", SDL_GetError());
        return -1;
    }

    SDL_GPUShader* vertexShader = SDL_ShaderCross_CompileGraphicsShaderFromSPIRV(
        device,
        &vertexInfo,
        &vertexMetadata->resource_info,
        0
    );

    if (vertexShader == nullptr) {
        SDL_Log("Vertex shader failed to compile: %s", SDL_GetError());
        return -1;
    }

    SDL_free(vertexMetadata);
    SDL_free(vertexCode);

    // And here is fragment shader
    size_t fragmentCodeSize;
    void* fragmentCode = SDL_LoadFile("resources/shaders/fragment.spv", &fragmentCodeSize);

    if (fragmentCode == nullptr) {
        SDL_Log("Fragment shader file failed to load: %s", SDL_GetError());
        return -1;
    }

    // frag shader info
    SDL_ShaderCross_SPIRV_Info fragmentInfo{};
    fragmentInfo.bytecode = (Uint8*)fragmentCode;
    fragmentInfo.bytecode_size = fragmentCodeSize;
    fragmentInfo.entrypoint = "main";
    fragmentInfo.shader_stage = SDL_SHADERCROSS_SHADERSTAGE_FRAGMENT;

    SDL_ShaderCross_GraphicsShaderMetadata* fragmentMetadata = SDL_ShaderCross_ReflectGraphicsSPIRV(
        (Uint8*)fragmentCode,
        fragmentCodeSize,
        0
    );

    SDL_GPUShader* fragmentShader = SDL_ShaderCross_CompileGraphicsShaderFromSPIRV(
        device,
        &fragmentInfo,
        &fragmentMetadata->resource_info,
        0
    );

    if (fragmentShader == nullptr) {
        SDL_Log("Fragment shader failed to compile: %s", SDL_GetError());
        return -1;
    }

    SDL_free(fragmentMetadata);
    SDL_free(fragmentCode);

    // Pipeline info stuff
    SDL_GPUGraphicsPipelineCreateInfo pipelineInfo{};

    pipelineInfo.vertex_shader = vertexShader;
    pipelineInfo.fragment_shader = fragmentShader;

    pipelineInfo.primitive_type = SDL_GPU_PRIMITIVETYPE_TRIANGLELIST;

    SDL_GPUVertexBufferDescription vertexBufferDescriptions[1];
    vertexBufferDescriptions[0].slot = 0;
    vertexBufferDescriptions[0].input_rate = SDL_GPU_VERTEXINPUTRATE_VERTEX;
    vertexBufferDescriptions[0].instance_step_rate = 0;
    vertexBufferDescriptions[0].pitch = sizeof(Vertex);

    pipelineInfo.vertex_input_state.num_vertex_buffers = 1;
    pipelineInfo.vertex_input_state.vertex_buffer_descriptions = vertexBufferDescriptions;

    // Describe vertex attribute layouts
    SDL_GPUVertexAttribute vertexAttributes[2];

    // Position
    vertexAttributes[0].buffer_slot = 0;
    vertexAttributes[0].location = 0;
    vertexAttributes[0].format = SDL_GPU_VERTEXELEMENTFORMAT_FLOAT3;
    vertexAttributes[0].offset = 0;

    // Color
    vertexAttributes[1].buffer_slot = 0;
    vertexAttributes[1].location = 1;
    vertexAttributes[1].format = SDL_GPU_VERTEXELEMENTFORMAT_FLOAT4;
    vertexAttributes[1].offset = sizeof(float) * 3;

    pipelineInfo.vertex_input_state.num_vertex_attributes = 2;
    pipelineInfo.vertex_input_state.vertex_attributes = vertexAttributes;

    // Color target
    SDL_GPUColorTargetDescription colorTargetDescriptions[1];
    colorTargetDescriptions[0] = {};
    colorTargetDescriptions[0].blend_state.enable_blend = true;
    colorTargetDescriptions[0].blend_state.color_blend_op = SDL_GPU_BLENDOP_ADD;
    colorTargetDescriptions[0].blend_state.alpha_blend_op = SDL_GPU_BLENDOP_ADD;
    colorTargetDescriptions[0].blend_state.src_color_blendfactor = SDL_GPU_BLENDFACTOR_SRC_ALPHA;
    colorTargetDescriptions[0].blend_state.dst_color_blendfactor = SDL_GPU_BLENDFACTOR_ONE_MINUS_SRC_ALPHA;
    colorTargetDescriptions[0].blend_state.src_alpha_blendfactor = SDL_GPU_BLENDFACTOR_SRC_ALPHA;
    colorTargetDescriptions[0].blend_state.dst_alpha_blendfactor = SDL_GPU_BLENDFACTOR_ONE_MINUS_SRC_ALPHA;
    colorTargetDescriptions[0].format = SDL_GetGPUSwapchainTextureFormat(device, window);

    pipelineInfo.target_info.num_color_targets = 1;
    pipelineInfo.target_info.color_target_descriptions = colorTargetDescriptions;

    // Create pipeline finally
    SDL_GPUGraphicsPipeline* graphicsPipeline = SDL_CreateGPUGraphicsPipeline(device, &pipelineInfo);

    if (graphicsPipeline == nullptr) {
        SDL_Log("Failed to create graphics pipeline: %s", SDL_GetError());
        return -1;
    }

    // Release shaders and stuff
    SDL_ReleaseGPUShader(device, vertexShader);
    SDL_ReleaseGPUShader(device, fragmentShader);

    // GPU buffer
    SDL_GPUBufferCreateInfo bufferInfo{};
    bufferInfo.size = sizeof(vertices);
    bufferInfo.usage = SDL_GPU_BUFFERUSAGE_VERTEX;
    SDL_GPUBuffer* vertexBuffer = SDL_CreateGPUBuffer(device, &bufferInfo);

    SDL_GPUTransferBufferCreateInfo transferInfo{};
    transferInfo.size = sizeof(vertices);
    transferInfo.usage = SDL_GPU_TRANSFERBUFFERUSAGE_UPLOAD;
    SDL_GPUTransferBuffer* transferBuffer = SDL_CreateGPUTransferBuffer(device, &transferInfo);

    // Lets me upload my vertex data by mapping buffer to a pointer
    Vertex* data = (Vertex*)SDL_MapGPUTransferBuffer(device, transferBuffer, false);

    SDL_memcpy(data, (void*)vertices, sizeof(vertices));

    SDL_UnmapGPUTransferBuffer(device, transferBuffer);

    // Copy vertex data to gpu
    SDL_GPUCommandBuffer* commandBuffer = SDL_AcquireGPUCommandBuffer(device);
    SDL_GPUCopyPass* copyPass = SDL_BeginGPUCopyPass(commandBuffer);

    SDL_GPUTransferBufferLocation location{};
    location.transfer_buffer = transferBuffer;
    location.offset = 0;

    // Where vertex data is uploaded
    SDL_GPUBufferRegion region{};
    region.buffer = vertexBuffer;
    region.size = sizeof(vertices);
    region.offset = 0;

    // Now we can actually upload it, phewwww
    SDL_UploadToGPUBuffer(copyPass, &location, &region, true);

    SDL_EndGPUCopyPass(copyPass);
    SDL_SubmitGPUCommandBuffer(commandBuffer);

    // Release transfer buffer
    SDL_ReleaseGPUTransferBuffer(device, transferBuffer);

    bool running = true;

    SDL_Event event;

    while (running) {
        const double now = ((double)SDL_GetTicks()) / 1000.0;

        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                running = false;
            }
            if (event.type == SDL_EVENT_KEY_DOWN && !event.key.repeat) {
                switch (event.key.key) {
                    case SDLK_ESCAPE:
                        running = false;
                        break;
                }
            }
        }

        SDL_GPUCommandBuffer* cmdbuf = SDL_AcquireGPUCommandBuffer(device);
        if (cmdbuf == nullptr) {
            SDL_Log("Could not acquire GPU Command Buffer: %s", SDL_GetError());
            return -1;
        }

        SDL_GPUTexture* swapchainTexture;
        Uint32 width, height;
        if (!SDL_WaitAndAcquireGPUSwapchainTexture(cmdbuf, window, &swapchainTexture, &width, &height)) {
            SDL_Log("Could not acquire Swapchain Texture: %s", SDL_GetError());
            return -1;
        }

        if (swapchainTexture != nullptr) {
            SDL_GPUColorTargetInfo colorTargetInfo = { 0 };
            colorTargetInfo.texture = swapchainTexture;
            colorTargetInfo.clear_color = SDL_FColor{ 0.3f, 0.4f, 0.5f, 1.0f };
            colorTargetInfo.load_op = SDL_GPU_LOADOP_CLEAR;
            colorTargetInfo.store_op = SDL_GPU_STOREOP_STORE;

            SDL_GPURenderPass* renderPass = SDL_BeginGPURenderPass(cmdbuf, &colorTargetInfo, 1, nullptr);

            SDL_BindGPUGraphicsPipeline(renderPass, graphicsPipeline);

            SDL_GPUBufferBinding bufferBindings[1];
            bufferBindings[0].buffer = vertexBuffer;
            bufferBindings[0].offset = 0;

            SDL_BindGPUVertexBuffers(renderPass, 0, bufferBindings, 1);

            timeUniform.time = SDL_GetTicksNS() / 1e9f;
            SDL_PushGPUFragmentUniformData(cmdbuf, 0, &timeUniform, sizeof(UniformBuffer));

            SDL_DrawGPUPrimitives(renderPass, 3, 1, 0, 0);

            SDL_EndGPURenderPass(renderPass);
        }

        SDL_SubmitGPUCommandBuffer(cmdbuf);
    }

    SDL_ReleaseGPUBuffer(device, vertexBuffer);

    SDL_ReleaseGPUGraphicsPipeline(device, graphicsPipeline);

    SDL_ReleaseWindowFromGPUDevice(device, window);
    SDL_DestroyGPUDevice(device);

    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}
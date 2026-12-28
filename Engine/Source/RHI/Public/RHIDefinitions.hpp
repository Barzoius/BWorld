#pragma once

#include <cstdint>
#include <array>
#include <vector>
#include <optional>

// enum class RHIInterfaceType
// {
//     Null,
//     D3D12,
//     Vulkan,
//     OpenGL,
// };

enum class ColorMode
{
    UNDEFINED = 0,
    
    SRGB,        
    UNORM,      
    HDR10,    
    
    COUNT,
};

enum class Format
{
    UNDEFINED = 0,

    // 8
    R8_UNORM,
	R8G8_UNORM,
	R8G8B8A8_UNORM,
	R8G8B8A8_SRGB,

	// 16 
	R16_UNORM,
	R16_SFLOAT,
	R16G16_UNORM,
	R16G16_SFLOAT,
	R16G16_SINT,
	R16G16B16A16_UNORM,
	R16G16B16A16_SFLOAT,

	// 32 
	R32_UINT,
	R32_SFLOAT,
	R32G32_SFLOAT,
	R32G32B32_SFLOAT,
	R32G32B32A32_SFLOAT,

	D32_SFLOAT_S8_UINT,

    COUNT,

};

enum class MemoryIntent : uint8_t 
{ 
	GpuOnly, 
	Upload, 
	Readback, 
	GpuUpload 
};


enum class MemoryAccess : uint8_t
{
    GpuOnly,    // textures, render targets, static meshes
    Upload,     // staging: CPU writes, GPU copies from it
    Dynamic,    // CPU writes often, GPU reads directly (per-frame uniforms)
    Readback,   // GPU writes, CPU reads
    Transient   // attachments that never need to be stored (tilers)
};

struct MemoryDesc
{
    MemoryAccess access    = MemoryAccess::GpuOnly;
    bool         dedicated = false;   // large or frequently resized resources
};

enum class BufferUsage : uint32_t 
{ 
	None=0, 
	Vertex=1<<0, 
	Index=1<<1, 
	Uniform=1<<2, 
	Storage=1<<3,
  	Indirect=1<<4, 
	CopySrc=1<<5, 
	CopyDst=1<<6, 
	TexelRead=1<<7, 
	TexelWrite=1<<8, 
	DeviceAddress=1<<9,
  	AccelStructStorage=1<<10, 
	AccelStructBuildInput=1<<11, 
	ShaderBindingTable=1<<12 
};

enum class TextureUsage : uint32_t 
{
	None=0, 
	Sampled=1<<0, 
	Storage=1<<1, 
	ColorTarget=1<<2,
  	DepthStencil=1<<3, 
	CopySrc=1<<4, 
	CopyDst=1<<5, 
	Transient=1<<6, 
	Present=1<<7 
};

constexpr TextureUsage operator|(TextureUsage a, TextureUsage b)
{
    return static_cast<TextureUsage>(static_cast<uint32_t>(a) | static_cast<uint32_t>(b));
}

enum class TextureDimension : uint8_t 
{ 
	Tex1D, 
	Tex2D, 
	Tex3D, 
	Cube, 
	Tex1DArray, 
	Tex2DArray, 
	CubeArray 
};

enum class ResourceState : uint32_t 
{ 
	Undefined=0, 
	Common=1, 
	VertexOrIndex=1<<1, 
	Uniform=1<<2,
  	ShaderRead=1<<3, 
	ShaderWrite=1<<4, 
	ColorTarget=1<<5, 
	DepthWrite=1<<6, 
	DepthRead=1<<7,
  	CopySrc=1<<8, 
	CopyDst=1<<9, 
	Indirect=1<<10, 
	Present=1<<11, 
	AccelStructRead=1<<12 
};



struct TextureDesc 
{
	uint32_t width=1, height=1, depth=1; 
	uint32_t mip_levels=1;
	uint32_t array_layers=1; 
	// the enum values match the sample counts (1, 2, 4, 8...)
    // careful when adding new apis !!!
	uint8_t sample_count=1;
	TextureDimension dimension = TextureDimension::Tex2D; 
  	Format format = Format::R8G8_UNORM;
  	TextureUsage usage{}; 
  	ResourceState initial_state = ResourceState::Undefined; 
  
  	bool keep_initial_state=false;

  	std::array<Format,4> view_formats{};  // mutable-format - typeless compatibility


	MemoryDesc memory_desc{};

  	//bool operator==(const TextureDesc&) const = default;
};

struct SwapchainDescriptor
{
	uint32_t  width;
	uint32_t  height;
	Format    format;
    ColorMode mode;
};


struct BufferDesc 
{
  uint64_t      size = 0;  
  BufferUsage   usage{};  
  //MemoryIntent  memory = MemoryIntent::GpuOnly;
  uint32_t      stride = 0;  
  Format        format = Format::UNDEFINED;   
  ResourceState initial_state = ResourceState::Common;  

  bool keep_initial_state = false;

  MemoryDesc memory_desc{};

//   bool operator==(const BufferDesc&) const = default;
};


class RHITextureView;

class RHITexture;


struct TextureViewDesc
{
	RHITexture* texture;
    Format format = Format::UNDEFINED;   // = same as the texture
    uint32_t baseMip = 0;   
	uint32_t mipCount = 1;
    uint32_t baseLayer = 0;
	uint32_t layerCount = 1;

	TextureViewDesc(RHITexture *texture): texture(texture) {};
};


enum class RHILoadOperation
{
    Load,
    Clear,
    DontCare
};

enum class RHIStoreOperation
{
    Store,
    DontCare
};

struct RHIClearColor
{
    float r = 0.0f;
    float g = 0.0f;
    float b = 0.0f;
    float a = 1.0f;
};

struct RHIColorAttachment
{
    //RHITextureView* texture = nullptr;

	TextureViewDesc view;

    RHILoadOperation loadOp = RHILoadOperation::Clear;
    RHIStoreOperation storeOp = RHIStoreOperation::Store;

    RHIClearColor clearColor{};
};

struct RHIDepthAttachment
{
    //RHITextureView* texture = nullptr;

	TextureViewDesc view;
	
    RHILoadOperation loadOp  = RHILoadOperation::Clear;
    RHIStoreOperation storeOp = RHIStoreOperation::Store;

    float    clearDepth = 1.0f;
    uint32_t clearStencil = 0;
};

struct RHIRenderingInfo
{
    // uint32_t width = 0;
    // uint32_t height = 0;

    std::vector<RHIColorAttachment> colorAttachments;

    std::optional<RHIDepthAttachment> depthAttachment;
};
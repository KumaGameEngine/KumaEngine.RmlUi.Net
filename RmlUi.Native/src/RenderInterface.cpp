#include "RmlNative.h"
#include "RmlUi/Core/RenderInterface.h"
#include <iostream>
#include <string>

typedef Rml::CompiledGeometryHandle(*onCompileGeometry)(const Rml::Vertex* vertices,
    int num_vertices,
    const int* indices,
    int num_indices);

typedef void(*onRenderGeometry)(Rml::CompiledGeometryHandle geometry,
    Rml::Vector2f translation,
    Rml::TextureHandle texture);

typedef void(*onReleaseGeometry)(Rml::CompiledGeometryHandle geometry);

typedef Rml::TextureHandle(*onLoadTexture)(Rml::Vector2i& texture_dimensions,
    const char* source);

typedef Rml::TextureHandle(*onGenerateTexture)(const Rml::byte* source,
    int num_bytes,
    Rml::Vector2i source_dimensions);

typedef void(*onReleaseTexture)(Rml::TextureHandle texture);

typedef void(*onEnableScissorRegion)(bool enable);

typedef void(*onSetScissorRegion)(int x, int y, int width, int height);

typedef void(*onSetTransform)(const Rml::Matrix4f* transform);

typedef Rml::LayerHandle(*onPushLayer)();

typedef void(*onCompositeLayers)(Rml::LayerHandle source,
    Rml::LayerHandle destination,
    Rml::BlendMode blend_mode,
    Rml::Span<const Rml::CompiledGeometryHandle> geometry_handles);

typedef void(*onPopLayer)();

typedef Rml::TextureHandle(*onSaveLayerAsTexture)();

typedef void(*onEnableClipMask)(bool enable);

typedef void(*onRenderToClipMask)(Rml::ClipMaskOperation operation,
    Rml::CompiledGeometryHandle geometry,
    Rml::Vector2f translation);

class RenderInterface : public Rml::RenderInterface {
private:
    ::onCompileGeometry m_onCompileGeometry;
    ::onRenderGeometry m_onRenderGeometry;
    ::onReleaseGeometry m_onReleaseGeometry;
    ::onLoadTexture m_onLoadTexture;
    ::onGenerateTexture m_onGenerateTexture;
    ::onReleaseTexture m_onReleaseTexture;
    ::onEnableScissorRegion m_onEnableScissorRegion;
    ::onSetScissorRegion m_onSetScissorRegion;
    ::onSetTransform m_onSetTransform;
    ::onPushLayer m_onPushLayer;
    ::onCompositeLayers m_onCompositeLayers;
    ::onPopLayer m_onPopLayer;
    ::onSaveLayerAsTexture m_onSaveLayerAsTexture;
    ::onEnableClipMask m_onEnableClipMask;
    ::onRenderToClipMask m_onRenderToClipMask;

public:
    explicit RenderInterface(::onCompileGeometry onCompileGeometry,
        ::onRenderGeometry onRenderGeometry,
        ::onReleaseGeometry onReleaseGeometry,
        ::onLoadTexture onLoadTexture,
        ::onGenerateTexture onGenerateTexture,
        ::onReleaseTexture onReleaseTexture,
        ::onEnableScissorRegion onEnableScissorRegion,
        ::onSetScissorRegion onSetScissorRegion,
        ::onSetTransform onSetTransform,
        ::onPushLayer onPushLayer,
        ::onCompositeLayers onCompositeLayers,
        ::onPopLayer onPopLayer,
        ::onSaveLayerAsTexture onSaveLayerAsTexture,
        ::onEnableClipMask onEnableClipMask,
        ::onRenderToClipMask onRenderToClipMask)
        : m_onCompileGeometry(onCompileGeometry),
        m_onRenderGeometry(onRenderGeometry),
        m_onReleaseGeometry(onReleaseGeometry),
        m_onLoadTexture(onLoadTexture),
        m_onGenerateTexture(onGenerateTexture),
        m_onReleaseTexture(onReleaseTexture),
        m_onEnableScissorRegion(onEnableScissorRegion),
        m_onSetScissorRegion(onSetScissorRegion),
        m_onSetTransform(onSetTransform),
        m_onPushLayer(onPushLayer),
        m_onCompositeLayers(onCompositeLayers),
        m_onPopLayer(onPopLayer),
        m_onSaveLayerAsTexture(onSaveLayerAsTexture),
        m_onEnableClipMask(onEnableClipMask),
        m_onRenderToClipMask(onRenderToClipMask) {}

    Rml::CompiledGeometryHandle CompileGeometry(Rml::Span<const Rml::Vertex> vertices, Rml::Span<const int> indices) override {
        if (!m_onCompileGeometry) return {};
        return (*m_onCompileGeometry)(vertices.data(), static_cast<int>(vertices.size()), indices.data(), static_cast<int>(indices.size()));
    }

    void RenderGeometry(Rml::CompiledGeometryHandle geometry, Rml::Vector2f translation, Rml::TextureHandle texture) override {
        if (m_onRenderGeometry) (*m_onRenderGeometry)(geometry, translation, texture);
    }

    void ReleaseGeometry(Rml::CompiledGeometryHandle geometry) override {
        if (m_onReleaseGeometry) (*m_onReleaseGeometry)(geometry);
    }

    Rml::TextureHandle LoadTexture(Rml::Vector2i& texture_dimensions, const Rml::String& source) override {
        if (!m_onLoadTexture) return {};
        return (*m_onLoadTexture)(texture_dimensions, source.c_str());
    }

    Rml::TextureHandle GenerateTexture(Rml::Span<const Rml::byte> source, Rml::Vector2i source_dimensions) override {
        if (!m_onGenerateTexture) return {};
        return (*m_onGenerateTexture)(source.data(), static_cast<int>(source.size()), source_dimensions);
    }

    void ReleaseTexture(Rml::TextureHandle texture) override {
        if (m_onReleaseTexture) (*m_onReleaseTexture)(texture);
    }

    void EnableScissorRegion(bool enable) override {
        if (m_onEnableScissorRegion) (*m_onEnableScissorRegion)(enable);
    }

    void SetScissorRegion(Rml::Rectanglei region) override {
        if (m_onSetScissorRegion) {
            (*m_onSetScissorRegion)(region.Left(), region.Top(), region.Width(), region.Height());
        }
    }

    void SetTransform(const Rml::Matrix4f* transform) override {
        if (m_onSetTransform) (*m_onSetTransform)(transform);
    }

    Rml::LayerHandle PushLayer() override {
        if (!m_onPushLayer) return {};
        return (*m_onPushLayer)();
    }

    void CompositeLayers(Rml::LayerHandle source, Rml::LayerHandle destination, Rml::BlendMode blend_mode, Rml::Span<const Rml::CompiledGeometryHandle> geometry_handles) override {
        if (m_onCompositeLayers) {
            (*m_onCompositeLayers)(source, destination, blend_mode, geometry_handles);
        }
    }

    void PopLayer() override {
        if (m_onPopLayer) (*m_onPopLayer)();
    }

    Rml::TextureHandle SaveLayerAsTexture() override {
        if (!m_onSaveLayerAsTexture) return {};
        return (*m_onSaveLayerAsTexture)();
    }

    void EnableClipMask(bool enable) override {
        if (m_onEnableClipMask) (*m_onEnableClipMask)(enable);
    }

    void RenderToClipMask(Rml::ClipMaskOperation operation, Rml::CompiledGeometryHandle geometry, Rml::Vector2f translation) override {
        if (m_onRenderToClipMask) (*m_onRenderToClipMask)(operation, geometry, translation);
    }
};

RMLUI_CAPI void* rml_RenderInterface_New(::onCompileGeometry onCompileGeometry,
    ::onRenderGeometry onRenderGeometry,
    ::onReleaseGeometry onReleaseGeometry,
    ::onLoadTexture onLoadTexture,
    ::onGenerateTexture onGenerateTexture,
    ::onReleaseTexture onReleaseTexture,
    ::onEnableScissorRegion onEnableScissorRegion,
    ::onSetScissorRegion onSetScissorRegion,
    ::onSetTransform onSetTransform,
    ::onPushLayer onPushLayer,
    ::onCompositeLayers onCompositeLayers,
    ::onPopLayer onPopLayer,
    ::onSaveLayerAsTexture onSaveLayerAsTexture,
    ::onEnableClipMask onEnableClipMask,
    ::onRenderToClipMask onRenderToClipMask) {
    return new RenderInterface(
        onCompileGeometry,
        onRenderGeometry,
        onReleaseGeometry,
        onLoadTexture,
        onGenerateTexture,
        onReleaseTexture,
        onEnableScissorRegion,
        onSetScissorRegion,
        onSetTransform,
        onPushLayer,
        onCompositeLayers,
        onPopLayer,
        onSaveLayerAsTexture,
        onEnableClipMask,
        onRenderToClipMask
    );
}

RMLUI_CAPI void rml_RenderInterface_Test(Rml::RenderInterface* render) {}
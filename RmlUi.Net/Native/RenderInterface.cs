using System;
using System.Numerics;
using System.Runtime.InteropServices;

namespace RmlUiNet.Native
{
    internal unsafe static class RenderInterface
    {
        [DllImport("RmlUiNative", CallingConvention = CallingConvention.Cdecl, EntryPoint = "rml_RenderInterface_New")]
        public static extern IntPtr Create(
            OnCompileGeometry onCompileGeometry,
            OnRenderGeometry onRenderGeometry,
            OnReleaseGeometry onReleaseGeometry,
            OnLoadTexture onLoadTexture,
            OnGenerateTexture onGenerateTexture,
            OnReleaseTexture onReleaseTexture,
            OnEnableScissorRegion onEnableScissorRegion,
            OnSetScissorRegion onSetScissorRegion,
            OnSetTransform onSetTransform,
            OnPushLayer onPushLayer,
            OnCompositeLayers onCompositeLayers,
            OnPopLayer onPopLayer,
            OnSaveLayerAsTexture onSaveLayerAsTexture,
            OnEnableClipMask onEnableClipMask,
            OnRenderToClipMask onRenderToClipMask
        );

        [UnmanagedFunctionPointer(CallingConvention.Cdecl)]
        internal delegate IntPtr OnCompileGeometry(Vertex* vertices, int vertexCount, int* indices, int indexCount);

        [UnmanagedFunctionPointer(CallingConvention.Cdecl)]
        internal delegate void OnRenderGeometry(IntPtr geometry, Vector2f translation, IntPtr texture);

        [UnmanagedFunctionPointer(CallingConvention.Cdecl)]
        internal delegate void OnReleaseGeometry(IntPtr geometry);

        [UnmanagedFunctionPointer(CallingConvention.Cdecl)]
        internal delegate IntPtr OnLoadTexture(ref Vector2i dimensions, string source);

        [UnmanagedFunctionPointer(CallingConvention.Cdecl)]
        internal delegate IntPtr OnGenerateTexture(byte* source, int numBytes, Vector2i dimensions);

        [UnmanagedFunctionPointer(CallingConvention.Cdecl)]
        internal delegate void OnReleaseTexture(IntPtr textureHandle);

        [UnmanagedFunctionPointer(CallingConvention.Cdecl)]
        internal delegate void OnEnableScissorRegion(bool enable);

        [UnmanagedFunctionPointer(CallingConvention.Cdecl)]
        internal delegate void OnSetScissorRegion(int x, int y, int width, int height);

        [UnmanagedFunctionPointer(CallingConvention.Cdecl)]
        internal delegate void OnSetTransform(IntPtr transform);

        [UnmanagedFunctionPointer(CallingConvention.Cdecl)]
        internal delegate IntPtr OnPushLayer();

        [UnmanagedFunctionPointer(CallingConvention.Cdecl)]
        internal delegate void OnCompositeLayers(IntPtr source, IntPtr destination, int blendMode, IntPtr* geometryHandles, int geometryCount);

        [UnmanagedFunctionPointer(CallingConvention.Cdecl)]
        internal delegate void OnPopLayer();

        [UnmanagedFunctionPointer(CallingConvention.Cdecl)]
        internal delegate IntPtr OnSaveLayerAsTexture();

        [UnmanagedFunctionPointer(CallingConvention.Cdecl)]
        internal delegate void OnEnableClipMask(bool enable);

        [UnmanagedFunctionPointer(CallingConvention.Cdecl)]
        internal delegate void OnRenderToClipMask(int operation, IntPtr geometry, Vector2f translation);

        [DllImport("RmlUiNative", CallingConvention = CallingConvention.Cdecl, EntryPoint = "rml_RenderInterface_Test")]
        public static extern void Test(IntPtr renderInterface);
    }
}
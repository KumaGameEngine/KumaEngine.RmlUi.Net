using System;
using System.Numerics;
using static RmlUiNet.Native.RenderInterface;

namespace RmlUiNet
{
    public unsafe class RenderInterface : RmlBase<RenderInterface>
    {
        private readonly OnCompileGeometry _onCompileGeometry;
        private readonly OnRenderGeometry _onRenderGeometry;
        private readonly OnReleaseGeometry _onReleaseGeometry;
        private readonly OnLoadTexture _onLoadTexture;
        private readonly OnGenerateTexture _onGenerateTexture;
        private readonly OnReleaseTexture _onReleaseTexture;
        private readonly OnEnableScissorRegion _onEnableScissorRegion;
        private readonly OnSetScissorRegion _onSetScissorRegion;
        private readonly OnSetTransform _onSetTransform;
        private readonly OnPushLayer _onPushLayer;
        private readonly OnCompositeLayers _onCompositeLayers;
        private readonly OnPopLayer _onPopLayer;
        private readonly OnSaveLayerAsTexture _onSaveLayerAsTexture;
        private readonly OnEnableClipMask _onEnableClipMask;
        private readonly OnRenderToClipMask _onRenderToClipMask;

        internal static RenderInterface? Create(IntPtr nativePtr)
        {
            return GetOrCreateCache(nativePtr, ptr => new RenderInterface(ptr));
        }

        internal RenderInterface(IntPtr nativePtr) : base(nativePtr)
        {
        }

        public RenderInterface() : base(IntPtr.Zero)
        {
            _onCompileGeometry = CompileGeometry;
            _onRenderGeometry = RenderGeometry;
            _onReleaseGeometry = ReleaseGeometry;
            _onLoadTexture = LoadTexture;
            _onGenerateTexture = GenerateTexture;
            _onReleaseTexture = ReleaseTexture;
            _onEnableScissorRegion = EnableScissorRegion;
            _onSetScissorRegion = SetScissorRegion;
            _onSetTransform = SetTransform;
            _onPushLayer = PushLayer;
            _onCompositeLayers = CompositeLayers;
            _onPopLayer = PopLayer;
            _onSaveLayerAsTexture = SaveLayerAsTexture;
            _onEnableClipMask = EnableClipMask;
            _onRenderToClipMask = RenderToClipMask;

            NativePtr = Native.RenderInterface.Create(
                _onCompileGeometry,
                _onRenderGeometry,
                _onReleaseGeometry,
                _onLoadTexture,
                _onGenerateTexture,
                _onReleaseTexture,
                _onEnableScissorRegion,
                _onSetScissorRegion,
                _onSetTransform,
                _onPushLayer,
                _onCompositeLayers,
                _onPopLayer,
                _onSaveLayerAsTexture,
                _onEnableClipMask,
                _onRenderToClipMask
            );

            ManuallyRegisterCache(NativePtr, this);
        }

        public virtual IntPtr CompileGeometry(Vertex* vertices, int vertexCount, int* indices, int indexCount)
        {
            return IntPtr.Zero;
        }

        public virtual void RenderGeometry(IntPtr geometry, Vector2f translation, IntPtr texture)
        {
        }

        public virtual void ReleaseGeometry(IntPtr geometry)
        {
        }

        public virtual IntPtr LoadTexture(ref Vector2i textureDimensions, string source)
        {
            textureDimensions = new Vector2i(0, 0);
            return IntPtr.Zero;
        }

        public virtual IntPtr GenerateTexture(byte* source, int numBytes, Vector2i dimensions)
        {
            return IntPtr.Zero;
        }

        public virtual void ReleaseTexture(IntPtr textureHandle)
        {
        }

        public virtual void EnableScissorRegion(bool enable)
        {
        }

        public virtual void SetScissorRegion(int x, int y, int width, int height)
        {
        }

        public virtual void SetTransform(IntPtr transform)
        {
        }

        public virtual IntPtr PushLayer()
        {
            return IntPtr.Zero;
        }

        public virtual void CompositeLayers(IntPtr source, IntPtr destination, int blendMode, IntPtr* geometryHandles, int geometryCount)
        {
        }

        public virtual void PopLayer()
        {
        }

        public virtual IntPtr SaveLayerAsTexture()
        {
            return IntPtr.Zero;
        }

        public virtual void EnableClipMask(bool enable)
        {
        }

        public virtual void RenderToClipMask(int operation, IntPtr geometry, Vector2f translation)
        {
        }

        public virtual void Test()
        {
            Native.RenderInterface.Test(NativePtr);
        }
    }
}
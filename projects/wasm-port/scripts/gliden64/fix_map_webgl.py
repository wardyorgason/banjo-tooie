#!/usr/bin/env python3
"""WebGL2 has no MAP_READ / UNSYNCHRONIZED / PERSISTENT buffer maps. Under __EMSCRIPTEN__,
use glBufferSubData for vertex uploads and glReadPixels into client memory for read-backs.
Backs up each file to <file>.bak10 before the first change."""
import io, os, shutil, sys

ROOT = "/home/ward/source/bt-bench/wasm/gfx/GLideN64/src/Graphics/OpenGLContext"

def edit(rel, old, new):
    path = os.path.join(ROOT, rel)
    with io.open(path, "r", encoding="utf-8", errors="surrogateescape", newline="") as f:
        text = f.read()
    if new in text:
        print("skip %s (already applied)" % rel); return
    crlf = "\r\n" in text
    o, n = (old.replace("\n", "\r\n"), new.replace("\n", "\r\n")) if crlf else (old, new)
    if text.count(o) != 1:
        print("FAIL %s: found %d" % (rel, text.count(o))); sys.exit(1)
    if not os.path.exists(path + ".bak10"):
        shutil.copy2(path, path + ".bak10")
    text = text.replace(o, n, 1)
    with io.open(path, "w", encoding="utf-8", errors="surrogateescape", newline="") as f:
        f.write(text)
    print("ok   %s" % rel)

# 1. BufferedDrawer: no persistent or unsynchronized maps.
edit("opengl_BufferedDrawer.cpp",
"""	if (m_glInfo.bufferStorage) {
		glBufferStorage(_buffer.type, _bufSize, nullptr, m_bufAccessBits);
		_buffer.data = (GLubyte*)glMapBufferRange(_buffer.type, 0, _bufSize, m_bufMapBits);
	} else {
		glBufferData(_buffer.type, _bufSize, nullptr, GL_DYNAMIC_DRAW);
	}
""",
"""#ifndef __EMSCRIPTEN__
	if (m_glInfo.bufferStorage) {
		glBufferStorage(_buffer.type, _bufSize, nullptr, m_bufAccessBits);
		_buffer.data = (GLubyte*)glMapBufferRange(_buffer.type, 0, _bufSize, m_bufMapBits);
	} else
#endif
	{
		// WebGL2: no buffer storage and no persistent maps; _updateBuffer uses glBufferSubData.
		glBufferData(_buffer.type, _bufSize, nullptr, GL_DYNAMIC_DRAW);
	}
""")
edit("opengl_BufferedDrawer.cpp",
"""	if (m_glInfo.bufferStorage) {
		memcpy(&_buffer.data[_buffer.offset], _data, _dataSize);
	} else {
		m_bindBuffer->bind(Parameter(_buffer.type), ObjectHandle(_buffer.handle));
		void* buffer_pointer = glMapBufferRange(_buffer.type, _buffer.offset, _dataSize, GL_MAP_WRITE_BIT | GL_MAP_UNSYNCHRONIZED_BIT);
		memcpy(buffer_pointer, _data, _dataSize);
		glUnmapBuffer(_buffer.type);
	}
""",
"""#ifdef __EMSCRIPTEN__
	// WebGL2 supports neither GL_MAP_UNSYNCHRONIZED_BIT nor persistent maps.
	m_bindBuffer->bind(Parameter(_buffer.type), ObjectHandle(_buffer.handle));
	glBufferSubData(_buffer.type, _buffer.offset, _dataSize, _data);
#else
	if (m_glInfo.bufferStorage) {
		memcpy(&_buffer.data[_buffer.offset], _data, _dataSize);
	} else {
		m_bindBuffer->bind(Parameter(_buffer.type), ObjectHandle(_buffer.handle));
		void* buffer_pointer = glMapBufferRange(_buffer.type, _buffer.offset, _dataSize, GL_MAP_WRITE_BIT | GL_MAP_UNSYNCHRONIZED_BIT);
		memcpy(buffer_pointer, _data, _dataSize);
		glUnmapBuffer(_buffer.type);
	}
#endif
""")

# 2. ContextImpl: unbuffered drawer and the glReadPixels colour reader under Emscripten.
edit("opengl_ContextImpl.cpp",
"""#ifndef FORCE_UNBUFFERED_DRAWER
		if (!m_glInfo.isGLESX""",
"""#if !defined(FORCE_UNBUFFERED_DRAWER) && !defined(__EMSCRIPTEN__)
		if (!m_glInfo.isGLESX""")
edit("opengl_ContextImpl.cpp",
"""	if (m_glInfo.bufferStorage && m_glInfo.renderer != Renderer::Intel)
		return new ColorBufferReaderWithBufferStorage""",
"""#ifdef __EMSCRIPTEN__
	// WebGL2 cannot map a GL_PIXEL_PACK_BUFFER for reading (no GL_MAP_READ_BIT).
	return new ColorBufferReaderWithReadPixels(_pTexture);
#endif

	if (m_glInfo.bufferStorage && m_glInfo.renderer != Renderer::Intel)
		return new ColorBufferReaderWithBufferStorage""")

# 3. PBOReadBuffer (depth buffer to RDRAM): read into client memory under Emscripten.
edit("opengl_BufferManipulationObjectFactory.cpp",
"""/*---------------CreatePixelReadBuffer-------------*/

class PBOReadBuffer : public graphics::PixelReadBuffer
{
public:
	PBOReadBuffer(CachedBindBuffer * _bind, size_t _size)
		: m_bind(_bind)
		, m_size(_size)
	{
""",
"""/*---------------CreatePixelReadBuffer-------------*/

#ifdef __EMSCRIPTEN__
// WebGL2 cannot map a GL_PIXEL_PACK_BUFFER for reading (no GL_MAP_READ_BIT):
// read the pixels straight into client memory instead.
class PBOReadBuffer : public graphics::PixelReadBuffer
{
public:
	PBOReadBuffer(CachedBindBuffer * _bind, size_t _size)
		: m_bind(_bind)
		, m_data(_size)
	{
	}

	void readPixels(s32 _x,s32 _y, u32 _width, u32 _height, graphics::Parameter _format, graphics::Parameter _type) override
	{
		glReadPixels(_x, _y, _width, _height, GLenum(_format), GLenum(_type), m_data.data());
	}

	void * getDataRange(u32 _offset, u32 _range) override
	{
		if (_offset >= m_data.size())
			return nullptr;
		return m_data.data() + _offset;
	}

	void closeReadBuffer() override {}

	void bind() override {
		m_bind->bind(graphics::Parameter(GL_PIXEL_PACK_BUFFER), graphics::ObjectHandle::null);
	}

	void unbind() override {}

private:
	CachedBindBuffer * m_bind;
	std::vector<u8> m_data;
};
#else
class PBOReadBuffer : public graphics::PixelReadBuffer
{
public:
	PBOReadBuffer(CachedBindBuffer * _bind, size_t _size)
		: m_bind(_bind)
		, m_size(_size)
	{
""")

edit("opengl_BufferManipulationObjectFactory.cpp",
"""	GLuint m_PBO;
};

template<typename T>""",
"""	GLuint m_PBO;
};
#endif // __EMSCRIPTEN__

template<typename T>""")
edit("opengl_BufferManipulationObjectFactory.cpp",
"""#include <assert.h>
#include <Graphics/Parameters.h>
""",
"""#include <assert.h>
#include <vector>
#include <Graphics/Parameters.h>
""")

# 4. ColorBufferReaderWithPixelBuffer (not created under Emscripten any more; guarded anyway).
edit("opengl_ColorBufferReaderWithPixelBuffer.cpp",
"""	GLenum format = GLenum(_params.colorFormat);
	GLenum type = GLenum(_params.colorType);

	m_bindBuffer->bind(Parameter(GL_PIXEL_PACK_BUFFER), ObjectHandle(m_PBO[m_curIndex]));""",
"""	GLenum format = GLenum(_params.colorFormat);
	GLenum type = GLenum(_params.colorType);

#ifdef __EMSCRIPTEN__
	// WebGL2 cannot map a GL_PIXEL_PACK_BUFFER for reading: read into client memory.
	m_bindBuffer->bind(Parameter(GL_PIXEL_PACK_BUFFER), ObjectHandle::null);
	glReadPixels(_params.x0, _params.y0, m_pTexture->width, _params.height, format, type, m_pixelData.data());
	_heightOffset = 0;
	_stride = m_pTexture->width;
	return m_pixelData.data();
#endif

	m_bindBuffer->bind(Parameter(GL_PIXEL_PACK_BUFFER), ObjectHandle(m_PBO[m_curIndex]));""")
edit("opengl_ColorBufferReaderWithPixelBuffer.cpp",
"""void ColorBufferReaderWithPixelBuffer::cleanUp()
{
	glUnmapBuffer(GL_PIXEL_PACK_BUFFER);""",
"""void ColorBufferReaderWithPixelBuffer::cleanUp()
{
#ifdef __EMSCRIPTEN__
	return;
#endif
	glUnmapBuffer(GL_PIXEL_PACK_BUFFER);""")

# 5. GLInfo: no buffer storage on WebGL2.
edit("opengl_GLInfo.cpp",
"""	bufferStorage = (!isGLESX && (numericVersion >= 44)) || Utils::isExtensionSupported(*this, "GL_ARB_buffer_storage") ||
			Utils::isExtensionSupported(*this, "GL_EXT_buffer_storage");
""",
"""	bufferStorage = (!isGLESX && (numericVersion >= 44)) || Utils::isExtensionSupported(*this, "GL_ARB_buffer_storage") ||
			Utils::isExtensionSupported(*this, "GL_EXT_buffer_storage");
#ifdef __EMSCRIPTEN__
	// WebGL2 has no glBufferStorage and no persistent/coherent/read maps.
	bufferStorage = false;
#endif
""")

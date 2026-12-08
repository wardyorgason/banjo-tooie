import importlib.util
import io
import os
import tempfile
import unittest


SPEC = importlib.util.spec_from_file_location('serve_coi', os.path.join(os.path.dirname(__file__), 'serve_coi.py'))
serve_coi = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(serve_coi)


class FakeHandler:
    def __init__(self, body=b'', content_length=None):
        self.headers = {'Content-Length': str(len(body) if content_length is None else content_length)}
        self.rfile = io.BytesIO(body)
        self.responses = []

    def send_error(self, code, message=''):
        self.responses.append(('error', code, message))

    def send_response(self, code):
        self.responses.append(('response', code))

    def end_headers(self):
        self.responses.append(('headers',))


class CaptureEndpointTests(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        serve_coi.CAPTURE_LOCK = __import__('threading').Lock()

    def tearDown(self):
        self.tmp.cleanup()

    def call(self, query, body=b'', length=None):
        handler = FakeHandler(body, length)
        serve_coi.handle_capture(handler, query, root=self.tmp.name)
        return handler

    def test_valid_capture_writes_bytes_and_returns_204(self):
        h = self.call('s=session_1&cap=cap_22&file=events.bin', b'event bytes')
        with open(os.path.join(self.tmp.name, 'session_1', 'cap_22', 'events.bin'), 'rb') as capture:
            self.assertEqual(capture.read(), b'event bytes')
        self.assertIn(('response', 204), h.responses)
        print('PASS valid capture writes to session/cap/file and returns 204')

    def test_page_png_is_saved_next_to_the_capture(self):
        # DEC-130: the page uploads what its canvas showed as page.png.
        png = b'\x89PNG\r\n\x1a\n' + b'\x00' * 64
        h = self.call('s=session_1&cap=cap_3297&file=page.png', png)
        with open(os.path.join(self.tmp.name, 'session_1', 'cap_3297', 'page.png'), 'rb') as shot:
            self.assertEqual(shot.read(), png)
        self.assertIn(('response', 204), h.responses)
        print('PASS page.png is accepted and written to session/cap/page.png')

    def test_rejects_invalid_names_and_traversal(self):
        for query in ('s=../x&cap=cap_1&file=a', 's=session&cap=..&file=a',
                      's=session&cap=cap_1&file=../a', 's=bad%2Fpath&cap=cap_1&file=a'):
            h = self.call(query, b'x')
            self.assertEqual(h.responses[0][1], 400, query)
        print('PASS bad session, cap, file and .. paths return 400')

    def test_rejects_symlinked_capture_directory(self):
        outside = os.path.join(self.tmp.name, 'outside')
        os.makedirs(outside)
        try:
            os.symlink(outside, os.path.join(self.tmp.name, 'session'))
        except OSError as error:
            self.skipTest('symlink creation unavailable: %s' % error)
        h = self.call('s=session&cap=cap_1&file=events.bin', b'x')
        self.assertEqual(h.responses[0][1], 400)
        self.assertFalse(os.path.exists(os.path.join(outside, 'cap_1', 'events.bin')))
        print('PASS symlinked session path returns 400 and does not escape root')

    def test_rejects_oversize_file_without_reading_body(self):
        h = self.call('s=session&cap=cap_1&file=large.bin', b'', 16 * 1024 * 1024 + 1)
        self.assertEqual(h.responses[0][1], 413)
        print('PASS files over 16 MiB return 413')

    def test_rejects_session_over_512_mib(self):
        path = os.path.join(self.tmp.name, 'session', 'cap_1', 'existing.bin')
        os.makedirs(os.path.dirname(path))
        with open(path, 'wb') as existing:
            existing.truncate(serve_coi.CAPTURE_MAX_SESSION)
        h = self.call('s=session&cap=cap_1&file=extra.bin', b'x')
        self.assertEqual(h.responses[0][1], 413)
        print('PASS session over 512 MiB returns 413')


if __name__ == '__main__':
    unittest.main(verbosity=2)

import http.server
import socketserver
import os

PORT = 8000
# 定义 Web 目录和信箱文件路径
WEB_DIR = "data/web"
CMD_FILE = "data/cmd.txt"

class CustomHandler(http.server.SimpleHTTPRequestHandler):
    def __init__(self, *args, **kwargs):
        # [核心修复] 直接告诉父类去 "data/web" 找网页文件
        # 这样我们就不需要自己写 os.chdir 来切换目录了，非常稳定！
        super().__init__(*args, directory=WEB_DIR, **kwargs)

    def do_POST(self):
        # 处理前端发来的命令接口
        if self.path == '/cmd':
            try:
                content_length = int(self.headers['Content-Length'])
                post_data = self.rfile.read(content_length).decode('utf-8')
                
                print(f"[Server] Received command: {post_data}")
                
                # 将命令写入 data/cmd.txt
                # 注意：因为我们没有切换工作目录，所以这里直接写相对路径是安全的
                with open(CMD_FILE, "w") as f:
                    f.write(post_data)
                
                # 回复前端
                self.send_response(200)
                self.end_headers()
                self.wfile.write(b"Command Sent")
            except Exception as e:
                print(f"Error handling POST: {e}")
                self.send_error(500, str(e))
        else:
            self.send_error(404, "API Not Found")

    # 屏蔽烦人的默认日志，只打印关键信息 (可选)
    def log_message(self, format, *args):
        # 只打印 POST 请求，忽略静态资源的 GET 请求日志，让终端清爽一点
        if "POST" in args[0] or "404" in args[1]:
            super().log_message(format, *args)

print(f"Starting OS-Web-Bridge on port {PORT}...")
print(f" - Web Root: {os.path.abspath(WEB_DIR)}")
print(f" - Cmd File: {os.path.abspath(CMD_FILE)}")

# [修复] 允许端口重用，防止 "Address already in use" 报错
socketserver.TCPServer.allow_reuse_address = True

try:
    with socketserver.TCPServer(("", PORT), CustomHandler) as httpd:
        print(f"Serving at http://localhost:{PORT}")
        httpd.serve_forever()
except KeyboardInterrupt:
    print("\nServer stopped.")
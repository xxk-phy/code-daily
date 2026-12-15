# democode

最小可运行的示例代码仓库，用来验证本机 Git/GitHub 链路是否通畅，也当作常用操作的速查。

## 运行

需要 Python 3.9+，无第三方依赖。

```
python hello.py
python hello.py --name xxk-phy --times 3
```

输出示例：

```
[1] Hello, xxk-phy! (2026-12-09)
[2] Hello, xxk-phy! (2026-12-09)
[3] Hello, xxk-phy! (2026-12-09)
```

## 文件

- `hello.py`：命令行参数解析 + 循环输出，演示最基础的可运行脚本。
- `git-quickstart.md`：从克隆到推送的常用命令。

## 本地链路

```
git clone https://github.com/xxk-phy/democode.git
cd democode
git add .
git commit -m "feat: your change"
git push
```

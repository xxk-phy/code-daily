# Git 常用操作速查

## 第一次用

```
git config --global user.name "xxk-phy"
git config --global user.email "x194318@qq.com"
```

## 克隆

```
git clone https://github.com/xxk-phy/democode.git
cd democode
```

## 日常三步

```
git status                 # 看改了什么
git add .                  # 暂存
git commit -m "feat: xxx"  # 提交
git push                   # 推送到 GitHub
```

## 拉取别人的改动

```
git pull
```

## 分支

```
git switch -c dev        # 新建并切到 dev
git push -u origin dev   # 首次推送并建立跟踪
git switch main          # 切回 main
```

## 撤销

```
git restore hello.py           # 丢弃工作区改动
git restore --staged hello.py  # 取消暂存
git reset --soft HEAD~1        # 撤销最近一次提交，改动保留
```

## 看历史

```
git log --oneline -10
git diff
git diff --staged
```

## 换远端地址

```
git remote -v
git remote set-url origin https://github.com/xxk-phy/democode.git
```

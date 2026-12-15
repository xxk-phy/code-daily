# code-daily

本地代码的每日自动快照仓库（私有）。

- 同步源：C:\Users\asus\GitHub 下的 democode、qis-lab、smartband-stm32、xxk-phy
- 同步方式：每天 23:00 由 Windows 计划任务 GitHubCodeDailySync 执行 _sync\sync.ps1，逐文件比对内容哈希，只提交有变化的文件
- 手动触发：右键运行该计划任务，或执行 pwsh -File C:\Users\asus\GitHub\_sync\sync.ps1
- 日志：C:\Users\asus\GitHub\_sync\log.txt

本文件不会被同步逻辑删除。
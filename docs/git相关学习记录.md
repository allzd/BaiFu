## 自己记录
### 覆盖最新提交
```bash
git add .
git commit --amend --no-edit
git push --force-with-lease
```

### 覆盖上次提交（修改名字）
```bash
git add .
git commit --amend -m "new name"
git push --force-with-lease
```

### 合并上一次的提交
```bash
git reset --soft HEAD~2
git commit -m "name"
git push --force-with-lease
```

### 测试
```bash
ping github.com
```

## AI生成相关基本语法

### 1. gitignore

#### 1.1 基础匹配语法

| 语法模板 | 说明 | 示例 |
| --- | --- | --- |
| `# 内容` | 注释 | `# Build artifacts` |
| `文件名` | 忽略任意层级中同名的文件或目录 | `mx.scratch` |
| `目录名/` | 忽略任意层级中的同名目录 | `build/` |
| `/文件名` | 忽略当前 gitignore 所在目录下的指定名称 | `/config.json` |
| `/目录名/` | 忽略当前 gitignore 所在目录下的指定目录 | `/build/` |
| `目录/文件名` | 忽略相对路径下的指定文件 | `Core/test.c` |
| `*` | 匹配零个或多个字符，不跨越路径分隔符 | `*.elf` |
| `?` | 匹配任意一个字符 | `test?.c` |
| `[字符集合]` | 匹配集合中的一个字符 | `test[abc].c` |
| `[字符范围]` | 匹配指定范围中的一个字符 | `test[0-9].c` |
| `**` | 在特定路径形式中匹配多级目录 | `logs/**/*.log` |
| `!规则` | 取消此前匹配的忽略规则 | `!README.txt` |
| `\特殊字符` | 转义特殊字符 | `\#test.txt` |

#### 1.2 路径匹配区别

假设 gitignore 位于项目根目录：

| 规则 | 根目录 build 文件 | 根目录 build 目录 | 子目录中的 build 文件 | 子目录中的 build 目录 |
| --- | --- | --- | --- | --- |
| `build` | 忽略 | 忽略 | 忽略 | 忽略 |
| `build/` | 保留 | 忽略 | 保留 | 忽略 |
| `/build` | 忽略 | 忽略 | 保留 | 保留 |
| `/build/` | 保留 | 忽略 | 保留 | 保留 |

总结：

- 开头的 `/`：限制匹配位置。
- 结尾的 `/`：限制匹配对象必须是目录。
- `*`：普通字符匹配，不跨越目录分隔符。
- `**/`：可以匹配零级或多级目录。
- `!`：取消忽略。

#### 1.3 当前工程中的忽略规则

| 规则 | 说明 |
| --- | --- |
| `/build/` | 忽略根目录下的编译产物和构建缓存 |
| `mx.scratch` | 忽略 CubeMX 使用的指定名称的临时文件 |
| `!.settings` | 取消对 .settings 的忽略 |
| `/MDK-ARM/` | 忽略不再使用的 Keil 工程 |
| `CMakeUserPresets.json` | 忽略本地个性化 CMake 配置 |
| `.DS_Store` | 忽略 macOS 系统文件 |
| `Thumbs.db` | 忽略 Windows 缩略图缓存 |

#### 1.4 注意事项

- gitignore 不会删除本地文件。
- gitignore 主要作用于尚未被 Git 跟踪的文件。
- 同一层级的规则发生冲突时，以最后一条匹配规则为准。
- 如果父目录已经被完全忽略，需要先取消对父目录的忽略，才能恢复其中的文件。
- 已经被 Git 跟踪的文件，需要从索引中移除后才能应用忽略规则。
- Git 默认不会忽略以 `.` 开头的隐藏文件和目录。

#### 1.5 相关命令

| 命令 | 说明 |
| --- | --- |
| `git status --ignored` | 查看包含被忽略文件在内的仓库状态 |
| `git check-ignore -v 文件路径` | 查看文件被哪一条规则忽略 |
| `git rm --cached 文件名` | 停止跟踪指定文件，但保留本地文件 |
| `git rm -r --cached 目录名` | 递归停止跟踪指定目录，但保留本地目录 |


### 2. git

#### 2.1 基本概念

| 概念 | 说明 |
| --- | --- |
| Working Directory | 工作区，即当前正在编辑的工程文件 |
| Staging Area | 暂存区，存放准备提交的文件状态 |
| Repository | Git 本地仓库，保存版本历史 |
| Commit | 一次正式的版本提交 |
| Branch | 分支，指向某条开发历史的可移动引用 |
| Tag | 标签，用于标记具有阶段性意义的提交 |
| HEAD | 当前检出的分支或提交位置 |
| Remote | 远程仓库 |
| Hash | 提交对象的唯一标识 |

基本流程：

    工作区 -- git add --> 暂存区 -- git commit --> 本地仓库

#### 2.2 初始化与用户配置

| 命令模板 | 说明 | 示例 |
| --- | --- | --- |
| `git --version` | 查看 Git 版本 | `git --version` |
| `git init` | 初始化本地仓库 | `git init` |
| `git init -b 分支名` | 初始化并指定主分支名称 | `git init -b main` |
| `git config --global user.name "名称"` | 设置全局用户名 | `git config --global user.name "User"` |
| `git config --global user.email "邮箱"` | 设置全局邮箱 | `git config --global user.email "user@example.com"` |
| `git config user.name "名称"` | 设置当前仓库的用户名 | `git config user.name "BaiFu"` |
| `git config --list` | 查看 Git 配置 | `git config --list` |
| `git config --global --list` | 查看 Git 全局配置 | `git config --global --list` |

#### 2.3 文件管理与提交

| 命令模板 | 说明 | 示例 |
| --- | --- | --- |
| `git status` | 查看当前工作区和暂存区状态 | `git status` |
| `git status -s` | 简洁显示文件状态 | `git status -s` |
| `git add 文件路径` | 将指定文件加入暂存区 | `git add Core/Src/main.c` |
| `git add 目录路径` | 将指定目录下的变化加入暂存区 | `git add BaiFu/` |
| `git add .` | 暂存当前目录及子目录中的变化 | `git add .` |
| `git add -A` | 暂存整个仓库中的所有文件变化 | `git add -A` |
| `git add -p` | 交互式选择需要暂存的修改片段 | `git add -p` |
| `git commit -m "说明"` | 将暂存区内容提交至本地仓库 | `git commit -m "feat: add LED controller"` |
| `git commit --amend` | 修改最近一次提交 | `git commit --amend` |
| `git rm 文件名` | 删除文件并暂存删除操作 | `git rm test.c` |
| `git mv 原路径 新路径` | 移动或重命名文件并暂存变化 | `git mv old.c new.c` |

#### 2.4 查看修改与历史记录

| 命令模板 | 说明 |
| --- | --- |
| `git diff` | 查看工作区相对于暂存区的未暂存修改 |
| `git diff --stat` | 统计未暂存修改的文件及行数 |
| `git diff --cached` | 查看暂存区相对于上一次提交的修改 |
| `git diff --cached --stat` | 统计准备提交的修改 |
| `git diff HEAD` | 查看已跟踪文件相对于当前提交的全部修改 |
| `git diff 提交1 提交2` | 比较两个历史版本 |
| `git log` | 查看完整提交历史 |
| `git log --oneline` | 简洁显示提交历史 |
| `git log --oneline --graph --all` | 图形化显示所有分支的提交历史 |
| `git log -p 文件路径` | 查看指定文件的修改历史 |
| `git show 提交编号` | 查看某次提交的详细内容 |
| `git show HEAD` | 查看当前提交 |
| `git show HEAD~1` | 查看前一个第一父提交 |
| `git ls-files` | 查看 Git 索引中的文件 |
| `git blame 文件路径` | 查看文件各行代码对应的提交信息 |

注意：git diff 默认不会显示尚未跟踪的新文件内容。

#### 2.5 文件状态标识

| 标识 | 英文名称 | 说明 |
| --- | --- | --- |
| `M` | Modified | 文件已修改 |
| `A` | Added | 文件已加入暂存区 |
| `D` | Deleted | 文件已删除 |
| `R` | Renamed | 文件已重命名 |
| `C` | Copied | 文件被识别为复制 |
| `??` | Untracked | 尚未被跟踪的文件 |
| `!!` | Ignored | 被忽略的文件 |

git status -s 通常显示两列状态：

- 第一列：暂存区相对于当前提交的变化。
- 第二列：工作区相对于暂存区的变化。

#### 2.6 撤销与版本恢复

| 命令模板 | 说明 | 注意事项 |
| --- | --- | --- |
| `git restore 文件路径` | 从暂存区恢复工作区文件 | 丢弃未暂存修改 |
| `git restore --staged 文件路径` | 将文件移出暂存区 | 保留工作区修改 |
| `git restore --staged .` | 取消当前目录下的暂存操作 | 保留工作区修改 |
| `git restore --source=提交编号 文件路径` | 从指定历史版本恢复工作区文件 | 覆盖对应工作区文件 |
| `git reset --soft 提交编号` | 移动 HEAD，保留暂存区和工作区 | 原有修改仍然处于暂存状态 |
| `git reset --mixed 提交编号` | 移动 HEAD 并重置暂存区 | 保留工作区文件 |
| `git reset --hard 提交编号` | 移动 HEAD 并重置暂存区及工作区 | 危险，可能丢失未提交修改 |
| `git revert 提交编号` | 创建一个新提交来撤销指定提交 | 保留原有历史 |
| `git reflog` | 查看本地 HEAD 等引用的移动历史 | 辅助找回误操作的提交 |
| `git clean -n` | 预览将被删除的未跟踪文件 | 不实际删除 |
| `git clean -fd` | 删除未跟踪的文件和目录 | 危险，谨慎使用 |

#### 2.7 分支管理

| 命令模板 | 说明 | 示例 |
| --- | --- | --- |
| `git branch` | 查看本地分支 | `git branch` |
| `git branch 分支名` | 创建分支，但不切换 | `git branch feature-uart` |
| `git switch 分支名` | 切换分支 | `git switch main` |
| `git switch -c 分支名` | 创建并切换到新分支 | `git switch -c feature-uart` |
| `git merge 分支名` | 将指定分支合并到当前分支 | `git merge feature-uart` |
| `git branch -d 分支名` | 安全删除已合并的分支 | `git branch -d feature-uart` |
| `git branch -D 分支名` | 强制删除分支 | 谨慎使用 |
| `git branch -m 新名称` | 重命名当前分支 | `git branch -m main` |

#### 2.8 标签管理

| 命令模板 | 说明 | 示例 |
| --- | --- | --- |
| `git tag` | 查看所有标签 | `git tag` |
| `git tag 标签名` | 为当前提交创建轻量标签 | `git tag v0.1.0` |
| `git tag 标签名 提交编号` | 为指定提交创建标签 | `git tag v0.1.0 82b728c` |
| `git tag -a 标签名 -m "说明"` | 创建带说明的附注标签 | `git tag -a v1.0.0 -m "First release"` |
| `git show 标签名` | 查看标签对应的信息 | `git show v0.1.0` |
| `git tag -d 标签名` | 删除本地标签 | `git tag -d v0.1.0` |
| `git switch --detach 标签名` | 检出标签对应的历史版本 | `git switch --detach v0.1.0` |

注意：检出标签会进入分离 HEAD 状态。
如果需要在历史版本上继续开发，建议创建新分支。

    git switch -c restore-v0.1.0 v0.1.0

#### 2.9 临时保存修改

| 命令模板 | 说明 |
| --- | --- |
| `git stash` | 临时保存已跟踪文件的未提交修改 |
| `git stash -u` | 同时保存尚未跟踪的文件 |
| `git stash push -m "说明"` | 临时保存并添加说明 |
| `git stash list` | 查看临时保存记录 |
| `git stash pop` | 恢复最近一次记录，成功后删除该记录 |
| `git stash apply` | 恢复最近一次记录，但保留该记录 |
| `git stash drop` | 删除最近一次临时保存记录 |
| `git stash clear` | 删除全部临时保存记录，谨慎使用 |

#### 2.10 远程仓库管理（暂未使用）

| 命令模板 | 说明 |
| --- | --- |
| `git clone 仓库地址` | 克隆远程仓库 |
| `git remote -v` | 查看远程仓库配置 |
| `git remote add origin 仓库地址` | 添加远程仓库 |
| `git remote remove origin` | 移除远程仓库关联 |
| `git push -u origin main` | 首次上传 main 分支并建立跟踪关系 |
| `git push` | 上传本地提交 |
| `git push origin --tags` | 上传所有本地标签 |
| `git fetch` | 获取远程更新，不自动合并当前分支 |
| `git pull` | 获取远程更新并按配置进行合并或变基 |

#### 2.11 常用 Commit 命名规范

参考 Conventional Commits 规范：

    类型(模块): 修改说明

其中模块名称可省略。

| 类型 | 说明 | 示例 |
| --- | --- | --- |
| `feat` | 新增功能 | `feat: add LED controller` |
| `fix` | 修复问题 | `fix: resolve UART receive error` |
| `docs` | 修改文档 | `docs: add CMake notes` |
| `refactor` | 重构代码，不改变原有功能 | `refactor: improve GPIO interface` |
| `perf` | 性能优化 | `perf: optimize message processing` |
| `style` | 修改代码格式，不改变代码逻辑 | `style: format source files` |
| `test` | 添加或修改测试 | `test: add protocol parser tests` |
| `build` | 修改构建系统或构建依赖 | `build: enable C++17` |
| `chore` | 其他维护工作 | `chore: update gitignore` |

#### 2.12 当前项目日常开发流程

完成代码修改及实机验证后：

    git status
    git diff
    git add .
    git diff --cached --stat
    git commit -m "feat: description"
    git log --oneline

完成重要阶段后：

    git tag v0.2.0

查看完整开发历史：

    git log --oneline --graph --all

当前项目只使用本地 Git 进行版本管理，暂不关联 GitHub。

#### 2.13 当前项目版本记录

| 版本 | 提交编号 | 说明 |
| --- | --- | --- |
| v0.1.0 | 82b728c | 完成 STM32F407 基础工程搭建及 LED 验证 |
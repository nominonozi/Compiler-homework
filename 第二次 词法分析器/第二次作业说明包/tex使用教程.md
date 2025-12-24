# 如何编译LaTeX报告

## 📋 前提条件

必须安装 **TeX Live** (推荐) 或 **MiKTeX**

验证安装：在终端运行 `xelatex --version`

## 🚀 编译方法

### 方法1：命令行编译（通用，适用所有系统）

```bash
xelatex report_template.tex
xelatex report_template.tex
```

**说明：** 编译两次是为了解决交叉引用和目录生成问题。

**重要：** 必须使用 `xelatex` 不是 `pdflatex`！

### 方法2：使用LaTeX编辑器

#### VS Code / Cursor
1. 安装 **LaTeX Workshop** 扩展
2. 打开 `report_template.tex`
3. 按 `Ctrl+S` 保存自动编译，或按 `Ctrl+Alt+B` 手动编译

#### TeXstudio / TeXworks
1. 打开 `report_template.tex`
2. 设置：选项 → 构建 → 默认编译器 → **XeLaTeX**
3. 点击绿色编译按钮

#### Overleaf (在线)
1. 上传所有文件到项目
2. 菜单 → 编译器 → 选择 **XeLaTeX**
3. 点击 Recompile

## ✅ 编译成功标志

- 生成 `report_template.pdf` 文件
- PDF中中文显示正常
- 代码高亮正确
- 页数约4-6页

## ⚠️ 常见问题

**Q: 提示找不到xelatex命令**  
A: 未安装TeX Live，请先安装

**Q: PDF中文显示为方框或乱码**  
A: 使用了pdflatex，必须改用xelatex编译

**Q: 编译报错**  
A: 查看 `report_template.log` 文件中的错误信息

## 🆘 技术支持

遇到问题可咨询 **DeepSeek** 或其他AI助手。


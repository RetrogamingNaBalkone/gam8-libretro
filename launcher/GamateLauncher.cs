using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Diagnostics;
using System.Drawing;
using System.IO;
using System.Linq;
using System.Runtime.InteropServices;
using System.Text.RegularExpressions;
using System.Windows.Forms;
using System.Xml;
using System.Xml.Linq;

namespace GamateLauncher
{
    internal static class Program
    {
        [STAThread]
        private static void Main()
        {
            Application.EnableVisualStyles();
            Application.SetCompatibleTextRenderingDefault(false);
            Application.Run(new LauncherForm());
        }
    }

    internal sealed class LauncherSettings
    {
        private const uint MoveFileReplaceExisting = 1;
        private static readonly string SettingsPath =
            Path.Combine(AppDomain.CurrentDomain.BaseDirectory, "GamateLauncher.settings.xml");

        public string RomDirectory = @"E:\Emulation\ROMS\Bit Corporation - Gamate\No-Intro";
        public string RetroArchDirectory = @"E:\Emulation\Emulators\RetroArch";
        public readonly HashSet<string> Favorites = new HashSet<string>(StringComparer.OrdinalIgnoreCase);

        public void Load()
        {
            if (!File.Exists(SettingsPath))
                return;

            var root = XElement.Load(SettingsPath);
            if (root.Name != "gamateLauncher")
                throw new InvalidDataException("Неизвестный формат настроек.");

            RomDirectory = ReadDirectory(root, "romDirectory", RomDirectory);
            RetroArchDirectory = ReadDirectory(root, "retroArchDirectory", RetroArchDirectory);
            var favorites = root.Element("favorites");
            Favorites.Clear();
            if (favorites != null)
            {
                Favorites.UnionWith(favorites.Elements("rom").Select(rom => rom.Value)
                    .Where(path => !String.IsNullOrWhiteSpace(path)));
            }
        }

        private static string ReadDirectory(XElement root, string name, string fallback)
        {
            string value = (string)root.Element(name);
            if (String.IsNullOrWhiteSpace(value))
                return fallback;
            string rootPath = Path.GetPathRoot(value);
            if (String.IsNullOrEmpty(rootPath) || rootPath.Length < 3)
                throw new InvalidDataException("Укажите полный путь к папке.");
            return Path.GetFullPath(value);
        }

        public void Save()
        {
            string temporaryPath = Path.Combine(AppDomain.CurrentDomain.BaseDirectory,
                "GamateLauncher.settings." + Guid.NewGuid().ToString("N") + ".tmp");
            try
            {
                new XElement("gamateLauncher",
                    new XElement("romDirectory", RomDirectory),
                    new XElement("retroArchDirectory", RetroArchDirectory),
                    new XElement("favorites", Favorites.OrderBy(path => path, StringComparer.OrdinalIgnoreCase)
                        .Select(path => new XElement("rom", path)))).Save(temporaryPath);

                if (!MoveFileEx(temporaryPath, SettingsPath, MoveFileReplaceExisting))
                {
                    var error = new Win32Exception(Marshal.GetLastWin32Error());
                    throw new IOException(error.Message, error);
                }
            }
            finally
            {
                File.Delete(temporaryPath);
            }
        }

        [DllImport("kernel32.dll", EntryPoint = "MoveFileExW", CharSet = CharSet.Unicode, SetLastError = true)]
        private static extern bool MoveFileEx(string existingPath, string newPath, uint flags);
    }

    internal sealed class LauncherForm : Form
    {
        private readonly LauncherSettings settings = new LauncherSettings();
        private readonly TextBox search = new TextBox();
        private readonly CheckBox favoritesOnly = new CheckBox();
        private readonly ListView games = new ListView();
        private readonly Label location = new Label();
        private readonly Label status = new Label();
        private readonly ImageList cartridgeImages = new ImageList();
        private readonly ToolTip tooltips = new ToolTip();
        private readonly ContextMenuStrip gameMenu = new ContextMenuStrip();
        private readonly ToolStripMenuItem favoriteCommand = new ToolStripMenuItem();
        private static readonly Regex NoIntroTags = new Regex(@"^(?<title>.+?)(?<tags>(?: \([^()]+\))+)$");
        private string[] romPaths = new string[0];
        private string folderError;

        public LauncherForm()
        {
            Text = "Gamate Launcher";
            Font = SystemFonts.MessageBoxFont;
            AutoScaleMode = AutoScaleMode.Dpi;
            StartPosition = FormStartPosition.CenterScreen;
            ClientSize = new Size(960, 620);
            MinimumSize = new Size(660, 360);

            var layout = new TableLayoutPanel
            {
                Dock = DockStyle.Fill,
                Padding = new Padding(16, 10, 16, 10),
                ColumnCount = 1,
                RowCount = 5
            };
            layout.ColumnStyles.Add(new ColumnStyle(SizeType.Percent, 100));
            layout.RowStyles.Add(new RowStyle(SizeType.Absolute, 40));
            layout.RowStyles.Add(new RowStyle(SizeType.Absolute, 26));
            layout.RowStyles.Add(new RowStyle(SizeType.Absolute, 44));
            layout.RowStyles.Add(new RowStyle(SizeType.Percent, 100));
            layout.RowStyles.Add(new RowStyle(SizeType.Absolute, 28));
            Controls.Add(layout);

            layout.Controls.Add(new Label
            {
                Text = "Gamate",
                Font = new Font(Font.FontFamily, 21, FontStyle.Bold),
                Dock = DockStyle.Fill,
                TextAlign = ContentAlignment.MiddleLeft
            }, 0, 0);

            location.Dock = DockStyle.Fill;
            location.TextAlign = ContentAlignment.MiddleLeft;
            location.AutoEllipsis = true;
            layout.Controls.Add(location, 0, 1);

            var toolbar = new TableLayoutPanel
            {
                Dock = DockStyle.Fill, ColumnCount = 6, RowCount = 1, Margin = Padding.Empty
            };
            toolbar.ColumnStyles.Add(new ColumnStyle(SizeType.AutoSize));
            toolbar.ColumnStyles.Add(new ColumnStyle(SizeType.Percent, 100));
            toolbar.ColumnStyles.Add(new ColumnStyle(SizeType.AutoSize));
            toolbar.ColumnStyles.Add(new ColumnStyle(SizeType.AutoSize));
            toolbar.ColumnStyles.Add(new ColumnStyle(SizeType.AutoSize));
            toolbar.ColumnStyles.Add(new ColumnStyle(SizeType.AutoSize));
            toolbar.Controls.Add(new Label { Text = "&Поиск", Anchor = AnchorStyles.Left, AutoSize = true }, 0, 0);
            search.AccessibleName = "Поиск игр";
            search.Anchor = AnchorStyles.Left | AnchorStyles.Right;
            search.TextChanged += (sender, args) => ShowGames();
            search.KeyDown += SearchKeyDown;
            toolbar.Controls.Add(search, 1, 0);
            favoritesOnly.Text = "&Избранное";
            favoritesOnly.AutoSize = true;
            favoritesOnly.Anchor = AnchorStyles.Left;
            favoritesOnly.CheckedChanged += (sender, args) => ShowGames();
            toolbar.Controls.Add(favoritesOnly, 2, 0);
            toolbar.Controls.Add(CreateButton("Обновить", ReloadGames), 3, 0);
            toolbar.Controls.Add(CreateButton("Папка ROM…", ChooseRomDirectory), 4, 0);
            toolbar.Controls.Add(CreateButton("Папка RetroArch…", ChooseRetroArchDirectory), 5, 0);
            layout.Controls.Add(toolbar, 0, 2);

            cartridgeImages.ImageSize = new Size(32, 32);
            cartridgeImages.ColorDepth = ColorDepth.Depth32Bit;
            cartridgeImages.Images.Add(CreateCartridgeIcon());
            games.AccessibleName = "Игры Gamate";
            games.Activation = ItemActivation.Standard;
            games.Dock = DockStyle.Fill;
            games.HideSelection = false;
            games.LargeImageList = cartridgeImages;
            games.MultiSelect = false;
            games.ShowItemToolTips = true;
            games.View = View.Tile;
            games.TileSize = new Size(272, 64);
            games.Columns.Add("Игра");
            games.Columns.Add("Издание");
            games.ItemActivate += (sender, args) => LaunchSelected();
            games.KeyDown += GamesKeyDown;
            games.MouseUp += (sender, args) =>
            {
                if (args.Button == MouseButtons.Right)
                    ShowGameMenu(games.GetItemAt(args.X, args.Y), args.Location);
            };
            favoriteCommand.Click += (sender, args) => ToggleFavorite((string)favoriteCommand.Tag);
            gameMenu.Items.Add(favoriteCommand);
            layout.Controls.Add(games, 0, 3);

            status.Dock = DockStyle.Fill;
            status.AutoEllipsis = true;
            status.TextAlign = ContentAlignment.MiddleLeft;
            layout.Controls.Add(status, 0, 4);

            Shown += (sender, args) =>
            {
                try
                {
                    settings.Load();
                }
                catch (Exception error)
                {
                    if (!IsFileError(error) && !(error is XmlException))
                        throw;
                    ShowError("Не удалось прочитать настройки.", error.Message);
                }
                ReloadGames();
                search.Focus();
            };
        }

        protected override void Dispose(bool disposing)
        {
            base.Dispose(disposing);
            if (disposing)
            {
                cartridgeImages.Dispose();
                tooltips.Dispose();
                gameMenu.Dispose();
            }
        }

        protected override bool ProcessCmdKey(ref Message message, Keys keys)
        {
            if (keys == Keys.F5)
            {
                ReloadGames();
                return true;
            }
            if (keys == (Keys.Control | Keys.F))
            {
                search.Focus();
                search.SelectAll();
                return true;
            }
            return base.ProcessCmdKey(ref message, keys);
        }

        private static Button CreateButton(string label, Action action)
        {
            var button = new Button
            {
                Text = label, AutoSize = true, Anchor = AnchorStyles.Left, MinimumSize = new Size(0, 29)
            };
            button.Click += (sender, args) => action();
            return button;
        }

        private static Bitmap CreateCartridgeIcon()
        {
            var icon = new Bitmap(32, 32);
            using (var graphics = Graphics.FromImage(icon))
            using (var outline = new SolidBrush(Color.FromArgb(38, 63, 54)))
            using (var label = new SolidBrush(Color.FromArgb(165, 190, 163)))
            {
                graphics.FillPolygon(outline, new[]
                {
                    new Point(5, 5), new Point(23, 5), new Point(27, 9),
                    new Point(27, 27), new Point(5, 27)
                });
                graphics.FillRectangle(label, 9, 10, 14, 8);
                graphics.FillRectangle(label, 10, 22, 12, 2);
            }
            return icon;
        }

        private void ChooseRomDirectory()
        {
            string directory = PickDirectory("Выберите папку с играми Gamate", settings.RomDirectory);
            if (directory == null)
                return;

            settings.RomDirectory = directory;
            SaveSettings();
            ReloadGames();
        }

        private void ChooseRetroArchDirectory()
        {
            string directory = PickDirectory("Выберите папку с retroarch.exe", settings.RetroArchDirectory);
            if (directory == null)
                return;

            settings.RetroArchDirectory = directory;
            SaveSettings();
        }

        private string PickDirectory(string description, string current)
        {
            using (var dialog = new FolderBrowserDialog
            {
                Description = description, SelectedPath = current, ShowNewFolderButton = false
            })
            {
                return dialog.ShowDialog(this) == DialogResult.OK ? dialog.SelectedPath : null;
            }
        }

        private bool SaveSettings()
        {
            try
            {
                settings.Save();
                return true;
            }
            catch (Exception error)
            {
                if (!IsFileError(error))
                    throw;
                ShowError("Не удалось сохранить настройки.", error.Message);
                return false;
            }
        }

        private void ReloadGames()
        {
            folderError = null;
            location.Text = settings.RomDirectory;
            tooltips.SetToolTip(location, settings.RomDirectory);
            try
            {
                romPaths = Directory.EnumerateFiles(settings.RomDirectory)
                    .Where(IsGame).OrderBy(Path.GetFileName, StringComparer.OrdinalIgnoreCase).ToArray();
            }
            catch (Exception error)
            {
                if (!IsFileError(error))
                    throw;
                romPaths = new string[0];
                folderError = "Не удалось открыть папку ROM. " + error.Message;
            }
            ShowGames();
        }

        private static bool IsGame(string path)
        {
            string extension = Path.GetExtension(path);
            string name = Path.GetFileName(path);
            return (extension.Equals(".zip", StringComparison.OrdinalIgnoreCase) ||
                    extension.Equals(".bin", StringComparison.OrdinalIgnoreCase)) &&
                !name.StartsWith("[BIOS]", StringComparison.OrdinalIgnoreCase) &&
                !name.StartsWith("gamate_bios_", StringComparison.OrdinalIgnoreCase);
        }

        private void ShowGames()
        {
            string query = search.Text.Trim();
            string selection = games.SelectedItems.Count == 0 ? null : (string)games.SelectedItems[0].Tag;
            int favoritesInFolder = 0;
            games.BeginUpdate();
            try
            {
                games.Items.Clear();
                foreach (string path in romPaths)
                {
                    bool isFavorite = settings.Favorites.Contains(path);
                    if (isFavorite)
                        favoritesInFolder++;
                    if (favoritesOnly.Checked && !isFavorite)
                        continue;

                    string name = Path.GetFileNameWithoutExtension(path);
                    if (name.IndexOf(query, StringComparison.OrdinalIgnoreCase) < 0)
                        continue;

                    Match tags = NoIntroTags.Match(name);
                    string title = tags.Success ? tags.Groups["title"].Value : name;
                    var item = new ListViewItem(isFavorite ? "★ " + title : title, 0)
                    {
                        Tag = path,
                        ToolTipText = Path.GetFileName(path)
                    };
                    item.SubItems.Add(tags.Success ? tags.Groups["tags"].Value.Trim() : Path.GetExtension(path));
                    games.Items.Add(item);
                    if (path == selection)
                    {
                        item.Selected = true;
                        item.Focused = true;
                        item.EnsureVisible();
                    }
                }
            }
            finally
            {
                games.EndUpdate();
            }

            string message = String.Format("Игры: {0} из {1}", games.Items.Count, romPaths.Length);
            if (folderError != null)
                message = folderError;
            else if (romPaths.Length == 0)
                message = "В папке нет игр в формате ZIP или BIN.";
            else if (favoritesOnly.Checked && favoritesInFolder == 0)
                message = "В этой папке пока нет игр в избранном.";
            else if (games.Items.Count == 0)
                message = "Игры не найдены.";
            else
                message += "   ·   Двойной щелчок или Enter   ·   Избранное в меню правого щелчка";

            status.Text = message;
            tooltips.SetToolTip(status, message);
        }

        private void GamesKeyDown(object sender, KeyEventArgs args)
        {
            if (args.KeyCode == Keys.Enter)
            {
                args.SuppressKeyPress = true;
                LaunchSelected();
            }
            else if ((args.KeyData == Keys.Apps || args.KeyData == (Keys.Shift | Keys.F10)) &&
                games.SelectedItems.Count != 0)
            {
                args.SuppressKeyPress = true;
                var item = games.SelectedItems[0];
                ShowGameMenu(item, new Point(item.Bounds.Left + 12, item.Bounds.Bottom));
            }
        }

        private void ShowGameMenu(ListViewItem item, Point position)
        {
            if (item == null)
                return;

            item.Selected = true;
            item.Focused = true;
            string path = (string)item.Tag;
            favoriteCommand.Tag = path;
            favoriteCommand.Text = settings.Favorites.Contains(path)
                ? "Убрать из избранного"
                : "Добавить в избранное";
            gameMenu.Show(games, position);
        }

        private void ToggleFavorite(string path)
        {
            bool added = settings.Favorites.Add(path);
            if (!added)
                settings.Favorites.Remove(path);

            if (SaveSettings())
                ShowGames();
            else if (added)
                settings.Favorites.Remove(path);
            else
                settings.Favorites.Add(path);
        }

        private void SearchKeyDown(object sender, KeyEventArgs args)
        {
            if (args.KeyCode != Keys.Down || games.Items.Count == 0)
                return;

            args.SuppressKeyPress = true;
            var item = games.SelectedItems.Count == 0 ? games.Items[0] : games.SelectedItems[0];
            games.Focus();
            item.Selected = true;
            item.Focused = true;
            item.EnsureVisible();
        }

        private void LaunchSelected()
        {
            if (games.SelectedItems.Count == 0)
                return;

            string rom = (string)games.SelectedItems[0].Tag;
            string retroArch = Path.Combine(settings.RetroArchDirectory, "retroarch.exe");
            string core = Path.Combine(settings.RetroArchDirectory, "cores", "gam8_libretro.dll");
            if (!File.Exists(retroArch))
                ShowError("Не найден RetroArch.", retroArch);
            else if (!File.Exists(core))
                ShowError("Не найдено ядро Gam8.", core);
            else if (!File.Exists(rom))
                ShowError("Не найден файл игры.", rom);
            else
            {
                try
                {
                    var start = new ProcessStartInfo
                    {
                        FileName = retroArch,
                        Arguments = "-L \"" + core + "\" \"" + rom + "\"",
                        WorkingDirectory = settings.RetroArchDirectory,
                        UseShellExecute = false
                    };
                    using (Process game = Process.Start(start))
                    {
                        if (game == null)
                            ShowError("Не удалось запустить RetroArch.", retroArch);
                    }
                }
                catch (Exception error)
                {
                    if (!IsFileError(error) && !(error is Win32Exception) &&
                        !(error is InvalidOperationException))
                        throw;
                    ShowError("Не удалось запустить RetroArch.", error.Message);
                }
            }
        }

        private static bool IsFileError(Exception error)
        {
            return error is IOException || error is InvalidDataException || error is UnauthorizedAccessException ||
                error is ArgumentException || error is NotSupportedException;
        }

        private void ShowError(string message, string detail)
        {
            MessageBox.Show(this, message + Environment.NewLine + Environment.NewLine + detail,
                Text, MessageBoxButtons.OK, MessageBoxIcon.Error);
        }
    }
}

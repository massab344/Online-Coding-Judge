// editor.js — Code editor with line numbers, tab handling, auto-brackets, syntax coloring

function attachEditor(textareaId, options) {
    options = options || {};
    var textarea = document.getElementById(textareaId);
    if (!textarea) return null;

    var container = textarea.parentElement;
    var codeArea = container.parentElement;
    var lineNumbers = codeArea.querySelector('.line-numbers');
    var highlight = container.querySelector('.code-highlight');

    if (options.initialValue) {
        textarea.value = options.initialValue;
    }
    if (options.readOnly) {
        textarea.readOnly = true;
    }

    function updateLineNumbers() {
        if (!lineNumbers) return;
        var lines = textarea.value.split('\n');
        var nums = '';
        for (var i = 1; i <= lines.length; i++) {
            nums += i + '\n';
        }
        lineNumbers.textContent = nums;
    }

    function syncScroll() {
        if (lineNumbers) {
            lineNumbers.scrollTop = textarea.scrollTop;
        }
        if (highlight) {
            highlight.scrollTop = textarea.scrollTop;
            highlight.scrollLeft = textarea.scrollLeft;
        }
    }

    // Syntax highlighting
    var keywords = ['int','long','bool','char','void','for','while','if','else',
        'return','true','false','const','auto','break','continue','do','switch',
        'case','default','static','unsigned','short','struct','class','new','delete',
        'sizeof','typedef','namespace','using','include','define'];

    function escapeHtml(text) {
        return text.replace(/&/g, '&amp;').replace(/</g, '&lt;').replace(/>/g, '&gt;');
    }

    function highlightCode(code) {
        var tokens = [];
        function stash(html) {
            tokens.push(html);
            return '\x01TOK' + (tokens.length - 1) + 'END\x01';
        }
        var escaped = escapeHtml(code);
        // Comments (single-line)
        escaped = escaped.replace(/(\/\/[^\n]*)/g, function(m) { return stash('<span class="hl-comment">' + m + '</span>'); });
        // Comments (multi-line)
        escaped = escaped.replace(/(\/\*[\s\S]*?\*\/)/g, function(m) { return stash('<span class="hl-comment">' + m + '</span>'); });
        // Strings
        escaped = escaped.replace(/("(?:[^"\\]|\\.)*"|'(?:[^'\\]|\\.)*')/g, function(m) { return stash('<span class="hl-string">' + m + '</span>'); });
        // Numbers
        escaped = escaped.replace(/\b(\d+\.?\d*)\b/g, function(m) { return stash('<span class="hl-number">' + m + '</span>'); });
        // Keywords
        var kwPattern = new RegExp('\\b(' + keywords.join('|') + ')\\b', 'g');
        escaped = escaped.replace(kwPattern, function(m) { return stash('<span class="hl-keyword">' + m + '</span>'); });
        // Restore stashed tokens
        escaped = escaped.replace(/\x01TOK(\d+)END\x01/g, function(_, i) { return tokens[parseInt(i)]; });
        return escaped;
    }

    var highlightTimeout = null;
    function updateHighlight() {
        if (!highlight) return;
        if (highlightTimeout) clearTimeout(highlightTimeout);
        highlightTimeout = setTimeout(function () {
            highlight.innerHTML = highlightCode(textarea.value) + '\n';
        }, 100);
    }

    function update() {
        updateLineNumbers();
        updateHighlight();
    }

    // Tab key handling
    textarea.addEventListener('keydown', function (e) {
        if (options.readOnly) return;

        var start = textarea.selectionStart;
        var end = textarea.selectionEnd;
        var val = textarea.value;

        if (e.key === 'Tab') {
            e.preventDefault();
            if (e.shiftKey) {
                // Remove indent
                var lineStart = val.lastIndexOf('\n', start - 1) + 1;
                var line = val.substring(lineStart);
                if (line.indexOf('    ') === 0) {
                    textarea.value = val.substring(0, lineStart) + val.substring(lineStart + 4);
                    textarea.selectionStart = Math.max(lineStart, start - 4);
                    textarea.selectionEnd = Math.max(lineStart, end - 4);
                }
            } else {
                // Insert 4 spaces
                textarea.value = val.substring(0, start) + '    ' + val.substring(end);
                textarea.selectionStart = textarea.selectionEnd = start + 4;
            }
            update();
        }

        // Auto-close brackets
        var pairs = { '(': ')', '[': ']', '{': '}', '"': '"', "'": "'" };
        if (pairs[e.key] && !e.ctrlKey && !e.altKey) {
            var close = pairs[e.key];
            // If typed closing char matches next char, skip over
            if (e.key === close && val[start] === close) {
                e.preventDefault();
                textarea.selectionStart = textarea.selectionEnd = start + 1;
                return;
            }
            e.preventDefault();
            textarea.value = val.substring(0, start) + e.key + close + val.substring(end);
            textarea.selectionStart = textarea.selectionEnd = start + 1;
            update();
        }

        // Skip over closing bracket if typed
        var closers = [')', ']', '}'];
        if (closers.indexOf(e.key) !== -1 && val[start] === e.key) {
            e.preventDefault();
            textarea.selectionStart = textarea.selectionEnd = start + 1;
        }

        // Smart enter
        if (e.key === 'Enter') {
            var before = val.substring(0, start);
            var after = val.substring(end);
            var lastChar = before[before.length - 1];
            var nextChar = after[0];

            if (lastChar === '{' && nextChar === '}') {
                e.preventDefault();
                var lineStart2 = before.lastIndexOf('\n') + 1;
                var currentLine = before.substring(lineStart2);
                var indent = '';
                for (var i = 0; i < currentLine.length; i++) {
                    if (currentLine[i] === ' ') indent += ' ';
                    else break;
                }
                var newText = '\n' + indent + '    \n' + indent;
                textarea.value = before + newText + after;
                textarea.selectionStart = textarea.selectionEnd = start + 1 + indent.length + 4;
                update();
            }
        }
    });

    textarea.addEventListener('input', update);
    textarea.addEventListener('scroll', syncScroll);
    textarea.addEventListener('keyup', update);

    // Initial render
    update();

    return {
        getValue: function () { return textarea.value; },
        setValue: function (s) {
            textarea.value = s;
            update();
        },
        focus: function () { textarea.focus(); }
    };
}

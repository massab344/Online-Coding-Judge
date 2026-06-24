// app.js — Shared utilities loaded on every page

async function fetchApi(method, path, body) {
    var opts = { method: method, credentials: 'include', headers: {} };
    if (body !== undefined) {
        opts.headers['Content-Type'] = 'application/json';
        opts.body = JSON.stringify(body);
    }
    var res = await fetch(path, opts);
    var json = null;
    try { json = await res.json(); } catch (e) {}
    if (!res.ok) {
        var err = { status: res.status, error: json ? json.error : null, message: json ? json.message : 'Request failed' };
        throw err;
    }
    return json;
}

function getCookie(name) {
    var cookies = document.cookie.split(';');
    for (var i = 0; i < cookies.length; i++) {
        var c = cookies[i].trim();
        if (c.indexOf(name + '=') === 0) {
            return c.substring(name.length + 1);
        }
    }
    return null;
}

function clearCookie(name) {
    document.cookie = name + '=; expires=Thu, 01 Jan 1970 00:00:00 UTC; path=/;';
}

function readSession() {
    return getCookie('session');
}

function renderNavbar() {
    var el = document.getElementById('navbar');
    if (!el) return;

    var session = readSession();
    if (!session) {
        el.innerHTML = '';
        return;
    }

    el.innerHTML =
        '<nav class="navbar">' +
            '<span class="navbar-logo" onclick="window.location.href=\'/dashboard.html\'">OOP Online Judge</span>' +
            '<div class="navbar-user">' +
                '<button class="navbar-user-btn" id="userMenuBtn">Menu &#9662;</button>' +
                '<div class="navbar-dropdown" id="userDropdown">' +
                    '<a href="/solutions.html">My Solutions</a>' +
                    '<button onclick="doLogout()">Logout</button>' +
                    '<button class="danger" onclick="startDeleteAccount()">Delete Account</button>' +
                '</div>' +
            '</div>' +
        '</nav>';

    var btn = document.getElementById('userMenuBtn');
    var dropdown = document.getElementById('userDropdown');

    btn.addEventListener('click', function () {
        dropdown.classList.toggle('open');
    });

    document.addEventListener('click', function (e) {
        if (!btn.contains(e.target) && !dropdown.contains(e.target)) {
            dropdown.classList.remove('open');
        }
    });

    fetchApi('GET', '/api/user/profile').then(function (data) {
        if (data && data.username) {
            btn.textContent = data.username + ' ▾';
        }
    }).catch(function () {});
}

async function ensureLoggedIn() {
    try {
        await fetchApi('GET', '/api/user/profile');
        return true;
    } catch (e) {
        clearCookie('session');
        window.location.href = '/login.html';
        return false;
    }
}

async function doLogout() {
    try {
        await fetchApi('POST', '/api/auth/logout');
    } catch (e) {}
    clearCookie('session');
    window.location.href = '/login.html';
}

function showToast(message, type) {
    var existing = document.querySelector('.toast');
    if (existing) existing.remove();

    var toast = document.createElement('div');
    toast.className = 'toast toast-' + (type || 'info');
    toast.textContent = message;
    document.body.appendChild(toast);

    setTimeout(function () {
        if (toast.parentNode) toast.remove();
    }, 3000);
}

function showError(elementId, message) {
    var el = document.getElementById(elementId);
    if (!el) return;
    el.textContent = message;
    el.style.display = 'block';
    var field = el.closest('.field');
    if (field) field.classList.add('field-error');
}

function clearError(elementId) {
    var el = document.getElementById(elementId);
    if (!el) return;
    el.textContent = '';
    el.style.display = 'none';
    var field = el.closest('.field');
    if (field) field.classList.remove('field-error');
}

function formatDate(epochSeconds) {
    if (!epochSeconds) return '-';
    var d = new Date(epochSeconds * 1000);
    var months = ['Jan','Feb','Mar','Apr','May','Jun','Jul','Aug','Sep','Oct','Nov','Dec'];
    return months[d.getMonth()] + ' ' + d.getDate() + ', ' + d.getFullYear();
}

function formatDuration(seconds) {
    if (seconds <= 0) return '0s';
    var h = Math.floor(seconds / 3600);
    var m = Math.floor((seconds % 3600) / 60);
    var s = seconds % 60;
    if (h > 0) return h + 'h ' + m + 'm';
    if (m > 0) return m + 'm';
    return s + 's';
}

function getQueryParam(name) {
    var params = new URLSearchParams(window.location.search);
    return params.get(name);
}

function startDeleteAccount() {
    var overlay = document.getElementById('deleteModal');
    if (!overlay) return;
    overlay.classList.add('open');
    document.getElementById('deleteStep1').style.display = 'block';
    document.getElementById('deleteStep2').style.display = 'none';
}

function closeDeleteModal() {
    var overlay = document.getElementById('deleteModal');
    if (overlay) overlay.classList.remove('open');
}

var deleteConfirmToken = null;

async function submitDeleteRequest() {
    var pw = document.getElementById('deletePassword').value;
    if (!pw) { showToast('Enter your password', 'error'); return; }
    try {
        var data = await fetchApi('POST', '/api/auth/delete-request', { password: pw });
        deleteConfirmToken = data.confirm_token;
        document.getElementById('deleteStep1').style.display = 'none';
        document.getElementById('deleteStep2').style.display = 'block';
    } catch (e) {
        showToast(e.message || 'Wrong password', 'error');
    }
}

async function submitDeleteConfirm() {
    var text = document.getElementById('deleteConfirmText').value;
    if (text !== 'DELETE') { showToast('Type DELETE to confirm', 'error'); return; }
    var pw = document.getElementById('deletePassword2').value;
    if (!pw) { showToast('Enter password', 'error'); return; }
    try {
        await fetchApi('POST', '/api/auth/account-confirm', {
            password: pw,
            confirm_token: deleteConfirmToken
        });
        clearCookie('session');
        showToast('Account deleted', 'success');
        setTimeout(function () { window.location.href = '/login.html'; }, 1000);
    } catch (e) {
        showToast(e.message || 'Deletion failed', 'error');
    }
}

// timer.js — Countdown timer for contest mode

function startTimer(elementId, totalSeconds, onZero) {
    var el = document.getElementById(elementId);
    if (!el) return null;

    var endEpoch = Math.floor(Date.now() / 1000) + totalSeconds;
    var interval = null;
    var fired = false;

    function pad(n) {
        return n < 10 ? '0' + n : '' + n;
    }

    function render() {
        var now = Math.floor(Date.now() / 1000);
        var remaining = endEpoch - now;
        if (remaining < 0) remaining = 0;

        var h = Math.floor(remaining / 3600);
        var m = Math.floor((remaining % 3600) / 60);
        var s = remaining % 60;
        el.textContent = pad(h) + ':' + pad(m) + ':' + pad(s);

        el.classList.remove('pulse-warn', 'pulse-critical');
        if (remaining <= 30) {
            el.classList.add('pulse-critical');
        } else if (remaining <= 300) {
            el.classList.add('pulse-warn');
        }

        if (remaining <= 0 && !fired) {
            fired = true;
            clearInterval(interval);
            if (onZero) onZero();
        }
    }

    render();
    interval = setInterval(render, 1000);

    return {
        stop: function () {
            clearInterval(interval);
        },
        getRemaining: function () {
            var now = Math.floor(Date.now() / 1000);
            var r = endEpoch - now;
            return r > 0 ? r : 0;
        }
    };
}

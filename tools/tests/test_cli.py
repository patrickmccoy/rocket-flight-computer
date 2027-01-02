import pytest

from rfc_tools import cli


@pytest.mark.parametrize("command", [cli.download, cli.decode, cli.plot, cli.compare])
def test_stub_fails_clearly(command, capsys, monkeypatch):
    monkeypatch.setattr("sys.argv", ["rfc"])
    assert command() == 1
    assert "not implemented" in capsys.readouterr().err

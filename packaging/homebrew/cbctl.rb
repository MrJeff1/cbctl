class Cbctl < Formula
  desc "Clipboard control CLI"
  homepage "https://github.com/MrJeff1/cbctl"
  url "https://github.com/MrJeff1/cbctl/archive/v1.0.tar.gz"
  version "1.0"

  def install
    system "make"
    bin.install "dist/cbctl"
  end
end
